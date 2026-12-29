#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../widget_host.c"
static int cancelled,handled,allowed,opened,freed;
static int initiated,success=1,webError,visibility,invalidations;static ULONG_PTR eventId=55;
static const WCHAR *uri;
static LONG getU(Obj*a,WCHAR**u){*u=(WCHAR*)uri;return 0;}
static LONG getUser(Obj*a,BOOL*u){*u=initiated;return 0;}
static LONG getId(Obj*a,ULONG_PTR*id){*id=eventId;return 0;}
static LONG getSuccess(Obj*a,BOOL*b){*b=success;return 0;}
static LONG getError(Obj*a,int*b){*b=webError;return 0;}
static LONG setVisible(Obj*a,BOOL b){visibility=b;return 0;}
static BOOL invalidate(HWND w,const RECT*r,BOOL erase){invalidations++;return 1;}
static BOOL clientRect(HWND w,RECT*r){r->left=r->top=0;r->right=350;r->bottom=500;return 1;}
static LONG bounds(Obj*a,RECT r){assert(r.right==350&&r.bottom==500);return 0;}
static LONG posChanged(Obj*a){return 0;}
BOOL (*InvalidateRect)(HWND,const RECT*,BOOL)=invalidate;
BOOL (*GetClientRect)(HWND,RECT*)=clientRect;
static LONG setCancel(Obj*a,BOOL x){cancelled=x;return 0;}
static LONG setHandled(Obj*a,BOOL x){handled=x;return 0;}
static LONG setPerm(Obj*a,int x){allowed=x;return 0;}
static HINSTANCE shell(HWND w,const WCHAR*verb,const WCHAR*file,const WCHAR*args,const WCHAR*cwd,int show){assert(eq(file,INVITE_URL)&&eq(verb,W("open")));opened++;return (HINSTANCE)33;}
static void taskfree(void*p){assert(p==(void*)uri);freed++;}
HINSTANCE (*ShellExecuteW)(HWND,const WCHAR*,const WCHAR*,const WCHAR*,const WCHAR*,int)=shell;
void (*CoTaskMemFree)(void*)=taskfree;
int main(void){
 void*vt[10]={0};Obj o={vt};vt[3]=(void*)getU;vt[4]=(void*)getUser;vt[8]=(void*)setCancel;vt[9]=(void*)getId;
 uri=WIDGET_URL;onNav(0,0,&o);assert(!cancelled&&!opened&&navStarted&&navigationId==55);
 uri=W("about:blank");onNav(0,0,&o);assert(!cancelled);
 uri=W("https://evil.invalid");onNav(0,0,&o);assert(cancelled&&!opened);
 initiated=1;uri=W("https://discord.gg/example");onNav(0,0,&o);assert(cancelled&&opened==1);
 puts("PASS: official direct widget/about:blank allowed; external navigation blocked; invitation uses fixed supplied URL");
 vt[6]=(void*)setHandled;vt[8]=(void*)getUser;uri=W("https://discord.com/invite/abc");onPopup(0,0,&o);assert(handled&&opened==2);
 uri=W("https://discord.gg.evil.invalid/test");onPopup(0,0,&o);assert(opened==2);
 initiated=0;uri=W("https://discord.gg/anything");onPopup(0,0,&o);assert(opened==2);
 puts("PASS: popups suppressed; only user-initiated Discord invite opens in default browser");
 vt[7]=(void*)setPerm;onPermission(0,0,&o);assert(allowed==2);puts("PASS: remote permission requests denied");
 Handler h;void *table[4];bindHandler(&h,table,&navIID,(void*)onNav);void *p=0;
 assert(qi(&h,&navIID,&p)==0&&p==&h);assert(qi(&h,&unk,&p)==0&&p==&h);assert(qi(&h,&permIID,&p)<0&&!p);
 puts("PASS: COM handler interface dispatch and GUIDs");
 void*ct[26]={0};Obj c={ct};ct[4]=(void*)setVisible;ct[6]=(void*)bounds;ct[23]=(void*)posChanged;controller=&c;host=(HWND)3;
 void*done[6]={0};Obj complete={done};done[3]=(void*)getSuccess;done[4]=(void*)getError;done[5]=(void*)getId;
 eventId=56;onCompleted(0,0,&complete);assert(!ready&&!visibility);
 eventId=55;onCompleted(0,0,&complete);assert(ready&&visibility==1);
 puts("PASS: browser stays hidden until matching successful navigation");
 success=0;webError=13;onCompleted(0,0,&complete);assert(failed&&!ready&&!visibility&&eq(errorCode,W("0xD150000D"))&&invalidations);
 puts("PASS: navigation error hides the black browser surface and produces a diagnostic code");
 return 0;
}
