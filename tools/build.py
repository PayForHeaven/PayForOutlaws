#!/usr/bin/env python3
"""Build a native Win64 PE from freestanding GCC/MS-ABI code using GNU binutils.
No external packages required (the checked-in .ico is sufficient).
"""
import pathlib, subprocess, struct, json, shutil, tempfile, argparse
P=pathlib.Path(__file__).resolve().parents[1]
BASE=0x140000000
def run(*a,**kw): return subprocess.check_output(a,cwd=P,**kw).decode()
def align(n,a):return (n+a-1)&~(a-1)
def pack(fmt,*v):return struct.pack('<'+fmt,*v)
def imports(path,widget=False):
    dlls=json.loads((P/'imports.json').read_text())
    if widget:dlls['WebView2Loader.dll']='CreateCoreWebView2EnvironmentWithOptions'
    out=['.section .idata,"aw",@progbits','.balign 8','.global import_begin,import_end,iat_begin,iat_end','import_begin:']
    for i,(dll,names) in enumerate(dlls.items()):
        out.append(f'.long ilt{i}-{BASE},0,0,dll{i}-{BASE},iat{i}-{BASE}')
    out+=['.zero 20','import_end:','.balign 8']
    for i,(dll,names) in enumerate(dlls.items()):
        out+=[f'ilt{i}:']+[f'.quad hn{i}_{j}-{BASE}' for j,n in enumerate(names.split())]+['.quad 0']
    out+=['iat_begin:']
    for i,(dll,names) in enumerate(dlls.items()):
        out+=[f'iat{i}:']
        for j,n in enumerate(names.split()):
            out += [f'.global {n}',f'{n}:',f'.quad hn{i}_{j}-{BASE}']
        out+=['.quad 0']
    out+=['iat_end:']
    for i,(dll,names) in enumerate(dlls.items()):
        out += [f'dll{i}: .asciz "{dll}"']
        for j,n in enumerate(names.split()):
            out+=['.balign 2',f'hn{i}_{j}: .short 0',f'.asciz "{n}"']
    path.write_text('\n'.join(out)+'\n')
def version_resource(setup,widget=False):
    def node(key,value=b'',children=(),text=False):
        k=key.encode('utf-16le')+b'\0\0'
        r=bytearray(pack('HHH',0,len(value)//2 if text else len(value),int(text))+k)
        r.extend(bytes(align(len(r),4)-len(r)));r.extend(value)
        if children:
            r.extend(bytes(align(len(r),4)-len(r)))
            for child in children:
                r.extend(bytes(align(len(r),4)-len(r)));r.extend(child)
        struct.pack_into('<H',r,0,len(r));return bytes(r)
    def string(key,value):return node(key,(value+'\0').encode('utf-16le'),text=True)
    fixed=pack('13I',0xFEEF04BD,0x00010000,0x00010004,0x00010000,0x00010004,0x00010000,0x3f,0,0x00040004,1,0,0,0)
    vals={'CompanyName':'Black Dragons','FileDescription':'Pay For Outlaws Discord Widget' if widget else 'Pay For Outlaws Setup' if setup else 'Pay For Outlaws - Private Session Manager',
          'FileVersion':'1.4.1','InternalName':'PayForOutlaws','OriginalFilename':'PayForOutlaws-Widget.exe' if widget else 'PayForOutlaws-Setup.exe' if setup else 'PayForOutlaws.exe',
          'ProductName':'Pay For Outlaws','ProductVersion':'1.4.1','LegalCopyright':'PayForHeaven / Black Dragons'}
    strings=node('StringFileInfo',children=[node('040904b0',children=[string(k,v) for k,v in vals.items()],text=True)],text=True)
    var=node('VarFileInfo',children=[node('Translation',pack('HH',0x409,1200))],text=True)
    return node('VS_VERSION_INFO',fixed,[strings,var])
def resources(ico,rva,setup,widget=False):
    res={}
    image_id=1
    # Group 1 and its image IDs remain exactly the original Windows app icon.
    # Group 2 is loaded only into the launcher/installer sidebar, never by the window class.
    icon_groups=[(1,ico)]
    if not widget:icon_groups.append((2,P/'assets/sidebar-dragon.ico'))
    for group_id,icon_file in icon_groups:
        raw=icon_file.read_bytes()
        n=struct.unpack_from('<H',raw,4)[0]
        group=raw[:6]
        for i in range(n):
            ent=raw[6+16*i:22+16*i]
            size,off=struct.unpack_from('<II',ent,8)
            res[(3,image_id,1033)]=raw[off:off+size]
            group+=ent[:12]+pack('H',image_id)
            image_id+=1
        res[(14,group_id,1033)]=group
    res[(16,1,1033)]=version_resource(setup,widget)
    res[(24,1,1033)]=b'''<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
<assemblyIdentity version="1.4.1.0" processorArchitecture="amd64" name="BlackDragons.PayForOutlaws" type="win32"/>
<description>Pay For Outlaws - Black Dragons</description>
<trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges><requestedExecutionLevel level="asInvoker" uiAccess="false"/></requestedPrivileges></security></trustInfo>
<application xmlns="urn:schemas-microsoft-com:asm.v3"><windowsSettings><dpiAware xmlns="http://schemas.microsoft.com/SMI/2005/WindowsSettings">true</dpiAware></windowsSettings></application>
<dependency><dependentAssembly><assemblyIdentity type="win32" name="Microsoft.Windows.Common-Controls" version="6.0.0.0" processorArchitecture="*" publicKeyToken="6595b64144ccf1df" language="*"/></dependentAssembly></dependency>
</assembly>'''
    if not setup and not widget:res[(24,1,1033)]=res[(24,1,1033)].replace(b'level="asInvoker"',b'level="requireAdministrator"')
    tree={}
    for (t,i,l),v in res.items():tree.setdefault(t,{}).setdefault(i,{})[l]=v
    buf=bytearray(); leaves=[]
    def directory(tree):
        pos=len(buf); entries=sorted(tree.items())
        buf.extend(pack('IIHHHH',0,0,0,0,0,len(entries))+bytes(8*len(entries)))
        for j,(k,v) in enumerate(entries):
            p=pos+16+j*8
            if isinstance(v,dict): target=directory(v)|0x80000000
            else:
                target=len(buf);buf.extend(bytes(16));leaves.append((target,v))
            struct.pack_into('<II',buf,p,k,target)
        return pos
    directory(tree)
    for pos,data in leaves:
        buf.extend(bytes(align(len(buf),4)-len(buf)));off=len(buf)
        buf.extend(data);struct.pack_into('<IIII',buf,pos,rva+off,len(data),0,0)
    return bytes(buf)
def create(out,defines,payload=None,widget=False):
    with tempfile.TemporaryDirectory() as td:
        t=pathlib.Path(td)
        imports(t/'imports.S',widget)
        assets=['.section .rodata,"a",@progbits']
        if not widget:
            assets+=['.global template_start,template_end','template_start:',f'.incbin "{P}/assets/startup.template"','template_end:','.balign 4','.global background_start','background_start:',f'.incbin "{P}/assets/frontier-background.bgr"']
        if payload:
            for tag,path in [('payload',payload),('widget_payload',payload.parent/'PayForOutlaws-Widget.exe'),('loader_payload',P/'third_party/webview2/WebView2Loader.dll'),('license_payload',P/'third_party/webview2/LICENSE.txt')]:
                assets+=['.balign 8',f'.global {tag}_start,{tag}_end',f'{tag}_start:',f'.incbin "{path}"',f'{tag}_end:']
        (t/'assets.S').write_text('\n'.join(assets)+'\n')
        (t/'link.ld').write_text(f'''ENTRY(entry)
SECTIONS {{
 . = {BASE+0x1000}; .text : {{ *(.text*) }}
 . = ALIGN(0x1000); .rdata : {{ *(.rodata*) }}
 . = ALIGN(0x1000); .data : {{ *(.data*) }}
 . = ALIGN(0x1000); .idata : {{ *(.idata*) }}
 . = ALIGN(0x1000); .bss : {{ *(.bss*) *(COMMON) }}
 /DISCARD/ : {{ *(.eh_frame*) *(.note*) *(.comment*) }}
}}''')
        args=['gcc','-c','-std=c11','-mabi=ms','-fshort-wchar','-ffreestanding','-fno-builtin','-fno-asynchronous-unwind-tables','-fno-unwind-tables','-fno-stack-protector','-fno-ident','-mno-red-zone','-fpie','-fstack-clash-protection','-Os','-Wall','-Wextra','-Wno-unused-parameter','-Wno-unused-function','-Wno-unused-variable','-Wno-misleading-indentation']+defines
        run(*args,'widget_host.c' if widget else 'app.c','-o',str(t/'app.o'))
        # Reject absolute relocations in C object code; Windows ASLR relies on position independence.
        for l in run('readelf','-rW',str(t/'app.o')).splitlines():
            if 'R_X86_64_' in l and not any(k in l for k in ('R_X86_64_PC32','R_X86_64_PLT32')):
                raise RuntimeError('Unexpected absolute relocation: '+l)
        run('as','-o',str(t/'imports.o'),str(t/'imports.S'))
        run('as','-o',str(t/'assets.o'),str(t/'assets.S'))
        run('ld','-T',str(t/'link.ld'),'-o',str(t/'app.elf'),str(t/'app.o'),str(t/'imports.o'),str(t/'assets.o'))
        syms={}
        for line in run('nm','-n',str(t/'app.elf')).splitlines():
            spl=line.split()
            if len(spl)==3:syms[spl[2]]=int(spl[0],16)-BASE
        sections=[]
        for line in run('objdump','-h',str(t/'app.elf')).splitlines():
            sp=line.split()
            if len(sp)<7 or not sp[0].isdigit():continue
            name=sp[1]
            if name not in ('.text','.rdata','.data','.idata','.bss'):continue
            size=int(sp[2],16);addr=int(sp[3],16)-BASE
            if size==0:continue
            attr={'.text':0x60000020,'.rdata':0x40000040,'.data':0xc0000040,'.idata':0xc0000040,'.bss':0xc0000080}[name]
            if name=='.bss':data=b''
            else:
                run('objcopy','--dump-section',name+'='+str(t/'sec'),str(t/'app.elf'))
                data=(t/'sec').read_bytes()
                assert len(data)==size
            sections.append([name,addr,size,data,attr])
        next_rva=align(max(s[1]+s[2] for s in sections),4096)
        rsrc=resources(P/'assets/PayForOutlaws.ico',next_rva, bool(payload),widget);sections.append(['.rsrc',next_rva,len(rsrc),rsrc,0x40000040])
        # All code/data is RIP-relative; no absolute image pointers are emitted by this build.
        # A legal block containing two IMAGE_REL_BASED_ABSOLUTE entries enables ASLR.
        reloc_rva=align(next_rva+len(rsrc),4096);reloc=pack('IIHH',0x1000,12,0,0)
        sections.append(['.reloc',reloc_rva,len(reloc),reloc,0x42000040])
        n=len(sections);hdr=align(0x80+4+20+240+40*n,512);rawptr=hdr
        h=bytearray(hdr);h[:2]=b'MZ';struct.pack_into('<I',h,0x3c,0x80);h[0x80:0x84]=b'PE\x00\x00'
        struct.pack_into('<HHIIIHH',h,0x84,0x8664,n,0,0,0,240,0x22)
        p=0x98
        codesz=sum(align(s[2],512) for s in sections if s[0]=='.text')
        datasz=sum(align(len(s[3]),512) for s in sections if s[0]!='.text')
        bsssz=sum(s[2] for s in sections if s[0]=='.bss')
        struct.pack_into('<HBBIIIIIQIIHHHHHHIIIIHHQQQQII',h,p,0x20b,1,0,codesz,datasz,bsssz,syms['entry'],0x1000,BASE,0x1000,512,6,0,1,0,6,0,0,align(reloc_rva+len(reloc),4096),hdr,0,2,0x8160,0x100000,0x10000,0x100000,0x10000,0,16)
        dd=p+112
        for i,va,sz in [(1,syms['import_begin'],syms['import_end']-syms['import_begin']),(2,next_rva,len(rsrc)),(5,reloc_rva,len(reloc)),(12,syms['iat_begin'],syms['iat_end']-syms['iat_begin'])]:
            struct.pack_into('<II',h,dd+8*i,va,sz)
        data=bytearray(h)
        for i,(name,va,vs,content,attr) in enumerate(sections):
            size=align(len(content),512);p=0x98+240+40*i
            struct.pack_into('<8sIIIIIIHHI',data,p,name.encode(),vs,va,size,rawptr if size else 0,0,0,0,0,attr)
            if size:data+=content+bytes(size-len(content));rawptr+=size
        out.write_bytes(data)
        print(f'{out}: {len(data):,} bytes')
def main():
    parser=argparse.ArgumentParser();parser.add_argument('--out',type=pathlib.Path,default=P.parent/'release');a=parser.parse_args()
    o=a.out.resolve();o.mkdir(parents=True,exist_ok=True)
    create(o/'PayForOutlaws-Widget.exe',[],widget=True)
    shutil.copyfile(P/'third_party/webview2/WebView2Loader.dll',o/'WebView2Loader.dll')
    shutil.copyfile(P/'third_party/webview2/LICENSE.txt',o/'WebView2-LICENSE.txt')
    create(o/'PayForOutlaws.exe',[])
    create(o/'PayForOutlaws-Setup.exe',['-DSETUP'],o/'PayForOutlaws.exe')
if __name__=='__main__':main()
