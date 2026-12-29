#!/usr/bin/env python3
"""Verify the actual PE resource manifests of both release executables."""
import pathlib,struct,sys,xml.etree.ElementTree as ET

def resource_data(path,typ,ident):
    b=path.read_bytes()
    pe=struct.unpack_from('<I',b,0x3c)[0]
    assert b[pe:pe+4]==b'PE\x00\x00'
    count=struct.unpack_from('<H',b,pe+6)[0]
    oh=struct.unpack_from('<H',b,pe+20)[0]
    opt=pe+24
    assert struct.unpack_from('<H',b,opt)[0]==0x20b
    rrva,rsize=struct.unpack_from('<II',b,opt+112+2*8)
    sec=opt+oh
    sections=[]
    for i in range(count):
        off=sec+40*i
        vsize,rva,rsz,raw=struct.unpack_from('<IIII',b,off+8)
        sections.append((rva,max(vsize,rsz),raw))
    def rawoff(rva):
        for addr,size,ofs in sections:
            if addr<=rva<addr+size:return ofs+rva-addr
        raise AssertionError('unmapped resource RVA')
    resource=rawoff(rrva)
    def lookup(offset,id):
        at=resource+offset
        named,num=struct.unpack_from('<HH',b,at+12)
        for i in range(named+num):
            name,val=struct.unpack_from('<II',b,at+16+8*i)
            if name==id:return val
        raise AssertionError(f'missing resource ID {id}')
    t=lookup(0,typ);assert t&0x80000000
    n=lookup(t&0x7fffffff,ident);assert n&0x80000000
    l=lookup(n&0x7fffffff,1033);assert not l&0x80000000
    rva,size=struct.unpack_from('<II',b,resource+l)
    return b[rawoff(rva):rawoff(rva)+size]
def manifest(path):
    root=ET.fromstring(resource_data(path,24,1))
    level=next(e for e in root.iter() if e.tag.endswith('requestedExecutionLevel')).attrib
    return level
if __name__=='__main__':
    d=pathlib.Path(sys.argv[1])
    app=manifest(d/'PayForOutlaws.exe')
    setup=manifest(d/'PayForOutlaws-Setup.exe')
    assert app=={'level':'requireAdministrator','uiAccess':'false'},app
    assert setup=={'level':'asInvoker','uiAccess':'false'},setup
    helper=manifest(d/'PayForOutlaws-Widget.exe')
    assert helper=={'level':'asInvoker','uiAccess':'false'},helper
    app_bytes=(d/'PayForOutlaws.exe').read_bytes()
    setup_bytes=(d/'PayForOutlaws-Setup.exe').read_bytes()
    helper_bytes=(d/'PayForOutlaws-Widget.exe').read_bytes()
    for name in ('PayForOutlaws.exe','PayForOutlaws-Widget.exe','WebView2Loader.dll','WebView2-LICENSE.txt'):
        assert (d/name).read_bytes() in setup_bytes,name
    assert b'WebView2Loader.dll' in helper_bytes and b'WebView2Loader.dll\0' not in app_bytes
    assert 'https://github.com/PayForHeaven'.encode('utf-16le') in app_bytes
    assert 'https://discord.com/widget?id=787953798722486332&theme=dark'.encode('utf-16le') in helper_bytes
    assert 'iframe src'.encode('utf-16le') not in helper_bytes
    print('PASS: standalone asInvoker WebView2 helper navigates directly to the official dark widget URL')
    # Compare every original Windows icon and both sidebar icons against their exact assets.
    assets=pathlib.Path(__file__).resolve().parents[1]/'assets'
    for name in ('PayForOutlaws.exe','PayForOutlaws-Setup.exe'):
        for group,ico in ((1,'PayForOutlaws.ico'),(2,'sidebar-dragon.ico')):
            raw=(assets/ico).read_bytes();g=resource_data(d/name,14,group)
            assert raw[:6]==g[:6]
            for i in range(struct.unpack_from('<H',raw,4)[0]):
                e=raw[6+16*i:22+16*i];ge=g[6+14*i:20+14*i]
                assert e[:12]==ge[:12]
                sz,off=struct.unpack_from('<II',e,8);img=struct.unpack_from('<H',ge,12)[0]
                assert resource_data(d/name,3,img)==raw[off:off+sz]
    print('PASS: both installer and launcher contain the silver sidebar dragon; original Windows icon is unchanged')
    source=(assets.parent/'app.c').read_text()
    hide=source.split('int hide[]={',1)[1].split('};',1)[0]
    assert 'I_GITHUB' not in hide
    assert 'button(I_GITHUB,140,643,101,25)' in source
    print('PASS: GitHub footer control is permanent across page navigation')
    print('PASS: GitHub footer URL embedded; browser DLL imported only by helper')
    print('PASS: setup embeds exact app, widget helper, SDK loader and license')
    print('PASS: actual app manifest requires Administrator (normal Windows UAC)')
    print('PASS: installer remains per-user/asInvoker and embeds the exact elevated app')
