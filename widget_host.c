/* The official Discord iframe runs in a separate, non-elevated WebView2 host.
   No host objects, web messages, credentials, or privileged IPC. */
#include "win.h"
#define W(x) ((const WCHAR*)L##x)
#define WIDGET_CLASS W("PayForOutlawsDiscordWidget141")
#define WIDGET_URL W("https://discord.com/widget?id=787953798722486332&theme=dark")
#define INVITE_URL W("https://discord.gg/x6KA6B2geB")
typedef struct { void**v; } Obj;
typedef struct { void**v; const GUID* iid; } Handler;
static HWND host,parent;static DWORD parentPid;
static Obj* controller,*webview;
static HBRUSH darkBrush;
static int failed,ready,ending,started,english,navStarted;
static DWORD startedAt,createdAt;static ULONG_PTR navigationId;static WCHAR errorCode[20];
static Handler envHandler,controllerHandler,navHandler,popupHandler,permissionHandler,completedHandler,processHandler;
static void *envV[4],*ctrV[4],*navV[4],*popupV[4],*permV[4],*completedV[4],*processV[4];
static const GUID unk={0,0,0,{0xc0,0,0,0,0,0,0,0x46}};
static const GUID envIID={0x4e8a3389,0xc9d8,0x4bd2,{0xb6,0xb5,0x12,0x4f,0xee,0x6c,0xc1,0x4d}};
static const GUID ctrIID={0x6c4819f3,0xc9b7,0x4260,{0x81,0x27,0xc9,0xf5,0xbd,0xe7,0xf6,0x8c}};
static const GUID navIID={0x9adbe429,0xf36d,0x432b,{0x9d,0xdc,0xf8,0x88,0x1f,0xbd,0x76,0xe3}};
static const GUID popupIID={0xd4c185fe,0xc81c,0x4989,{0x97,0xaf,0x2d,0x3f,0xa7,0xab,0x56,0x51}};
static const GUID permIID={0x15e1c6a3,0xc72a,0x4df3,{0x91,0xd7,0xd0,0x97,0xfb,0xec,0x6b,0xfd}};
static const GUID completedIID={0xd33a35bf,0x1c49,0x4f98,{0x93,0xab,0x00,0x6e,0x05,0x33,0xfe,0x1c}};
static const GUID processIID={0x79e0aea4,0x990b,0x42d9,{0xaa,0x1d,0x0f,0xcc,0x2e,0x5b,0xc7,0xf1}};
static const GUID controller2IID={0xc979903e,0xd4ca,0x4228,{0x92,0xeb,0x47,0xee,0x3f,0xa9,0x6e,0xab}};
typedef struct { BYTE A,R,G,B; } WvColor;

static void zap(void*p,SIZE_T n){BYTE*d=p;while(n--)*d++=0;}
static int eq(const WCHAR*a,const WCHAR*b){if(!a||!b)return 0;while(*a&&*b&&*a==*b){a++;b++;}return *a==*b;}
static int prefix(const WCHAR*a,const WCHAR*b){if(!a)return 0;while(*b)if(*a++!=*b++)return 0;return 1;}
static int guidEq(const GUID*a,const GUID*b){if(!a||!b)return 0;for(unsigned i=0;i<sizeof(GUID);i++)if(((const BYTE*)a)[i]!=((const BYTE*)b)[i])return 0;return 1;}
static DWORD add(Handler*h){(void)h;return 2;}static DWORD release(Handler*h){(void)h;return 1;}
static LONG qi(Handler*h,const GUID*i,void**p){if(!p)return (LONG)0x80004003u;*p=0;if(!guidEq(i,h->iid)&&!guidEq(i,&unk))return (LONG)0x80004002u;*p=h;add(h);return 0;}
static void bindHandler(Handler*h,void**table,const GUID*i,void*f){table[0]=(void*)qi;table[1]=(void*)add;table[2]=(void*)release;table[3]=f;h->v=table;h->iid=i;}
static void objrelease(Obj*p){if(p)((DWORD(*)(Obj*))p->v[2])(p);}
static int failedResult(LONG r){return r<0;}
static void showError(DWORD code){
 failed=1;ready=0;
 const WCHAR*hex=W("0123456789ABCDEF");errorCode[0]='0';errorCode[1]='x';for(int i=0;i<8;i++)errorCode[2+i]=hex[(code>>(28-i*4))&15u];errorCode[10]=0;
 if(controller)((LONG(*)(Obj*,BOOL))controller->v[4])(controller,0);if(host)InvalidateRect(host,0,1);
}
static void syncBounds(void){if(!controller||!host)return;RECT r;if(GetClientRect(host,&r))((LONG(*)(Obj*,RECT))controller->v[6])(controller,r);((LONG(*)(Obj*))controller->v[23])(controller);}
static void openInvite(void){ShellExecuteW(host,W("open"),INVITE_URL,0,0,1);}
static int inviteLink(const WCHAR*u){return prefix(u,W("https://discord.gg/"))||prefix(u,W("https://discord.com/invite/"))||prefix(u,W("https://discordapp.com/invite/"));}
static LONG onNav(Handler*h,Obj*sender,Obj*args){
 (void)h;(void)sender;WCHAR*u=0;BOOL user=0;
 if(!args)return 0;
 ((LONG(*)(Obj*,WCHAR**))args->v[3])(args,&u);
 ((LONG(*)(Obj*,BOOL*))args->v[4])(args,&user);
 if(eq(u,WIDGET_URL)){
  ULONG_PTR id=0;if(((LONG(*)(Obj*,ULONG_PTR*))args->v[9])(args,&id)>=0){navigationId=id;navStarted=1;}
 }else if(!eq(u,W("about:blank"))){
  ((LONG(*)(Obj*,BOOL))args->v[8])(args,1);
  if(user&&inviteLink(u))openInvite();
 }
 if(u)CoTaskMemFree(u);return 0;
}
static LONG onPopup(Handler*h,Obj*sender,Obj*args){
 (void)h;(void)sender;if(!args)return 0;WCHAR*u=0;BOOL user=0;
 ((LONG(*)(Obj*,BOOL))args->v[6])(args,1);
 ((LONG(*)(Obj*,WCHAR**))args->v[3])(args,&u);
 ((LONG(*)(Obj*,BOOL*))args->v[8])(args,&user);
 if(user&&inviteLink(u))openInvite();if(u)CoTaskMemFree(u);return 0;
}
static LONG onPermission(Handler*h,Obj*sender,Obj*args){(void)h;(void)sender;if(args)((LONG(*)(Obj*,int))args->v[7])(args,2);return 0;}
static LONG onCompleted(Handler*h,Obj*sender,Obj*args){
 (void)h;(void)sender;if(ending||failed||!args||!navStarted)return 0;
 ULONG_PTR id=0;BOOL success=0;int error=0;
 if(((LONG(*)(Obj*,ULONG_PTR*))args->v[5])(args,&id)<0||id!=navigationId)return 0;
 LONG hr=((LONG(*)(Obj*,BOOL*))args->v[3])(args,&success);
 if(hr<0){showError((DWORD)hr);return 0;}
 if(!success){((LONG(*)(Obj*,int*))args->v[4])(args,&error);showError(0xD1500000u|(DWORD)error);return 0;}
 ready=1;syncBounds();
 hr=((LONG(*)(Obj*,BOOL))controller->v[4])(controller,1);
 if(hr<0)showError((DWORD)hr);else InvalidateRect(host,0,1);
 return 0;
}
static LONG onProcessFailed(Handler*h,Obj*sender,Obj*args){(void)h;(void)sender;(void)args;if(!ending)showError(0xD1500010u);return 0;}
static LONG onController(Handler*h,LONG hr,Obj*obj){
 (void)h;if(ending||failed)return 0;if(failedResult(hr)||!obj){showError(hr<0?(DWORD)hr:0xD1500001u);return 0;}
 controller=obj;((DWORD(*)(Obj*))obj->v[1])(obj);
 /* The host is already positioned, shown and owned before Chromium starts. */
 ((LONG(*)(Obj*,BOOL))obj->v[4])(obj,0);
 Obj*c2=0;
 if(((LONG(*)(Obj*,const GUID*,void**))obj->v[0])(obj,&controller2IID,(void**)&c2)>=0&&c2){
  WvColor color={255,30,31,34};((LONG(*)(Obj*,WvColor))c2->v[27])(c2,color);objrelease(c2);
 }
 LONG r=((LONG(*)(Obj*,Obj**))obj->v[25])(obj,&webview);
 if(failedResult(r)||!webview){showError(r<0?(DWORD)r:0xD1500002u);return 0;}
 Obj*settings=0;r=((LONG(*)(Obj*,Obj**))webview->v[3])(webview,&settings);
 if(failedResult(r)||!settings){showError(r<0?(DWORD)r:0xD1500003u);return 0;}
 /* Block every native bridge; retain JavaScript for the real widget. */
 const unsigned disabled[]={6,8,10,12,14,16,18};
 for(unsigned i=0;i<sizeof(disabled)/sizeof(disabled[0]);i++){
  r=((LONG(*)(Obj*,BOOL))settings->v[disabled[i]])(settings,0);
  if(r<0){objrelease(settings);showError((DWORD)r);return 0;}
 }
 objrelease(settings);
 long long t=0;
 if((r=((LONG(*)(Obj*,Handler*,long long*))webview->v[7])(webview,&navHandler,&t))<0||
    (r=((LONG(*)(Obj*,Handler*,long long*))webview->v[15])(webview,&completedHandler,&t))<0||
    (r=((LONG(*)(Obj*,Handler*,long long*))webview->v[44])(webview,&popupHandler,&t))<0||
    (r=((LONG(*)(Obj*,Handler*,long long*))webview->v[23])(webview,&permissionHandler,&t))<0||
    (r=((LONG(*)(Obj*,Handler*,long long*))webview->v[25])(webview,&processHandler,&t))<0){showError((DWORD)r);return 0;}

 syncBounds();
 /* Navigate to Discord's exact public widget page directly. This avoids
    an about:blank iframe layer that could be blocked or rendered black. */
 r=((LONG(*)(Obj*,const WCHAR*))webview->v[5])(webview,WIDGET_URL);
 if(r<0)showError((DWORD)r);else InvalidateRect(host,0,1);
 return 0;
}
static LONG onEnvironment(Handler*h,LONG hr,Obj*env){
 (void)h;if(ending||failed)return 0;if(failedResult(hr)||!env){showError(hr<0?(DWORD)hr:0xD1500004u);return 0;}
 LONG r=((LONG(*)(Obj*,HWND,Handler*))env->v[3])(env,host,&controllerHandler);if(r<0)showError((DWORD)r);return 0;
}
static void beginBrowser(void){
 if(started||failed||ending||!host||GetParent(host)!=parent||!IsWindowVisible(host))return;
 started=1;startedAt=GetTickCount();InvalidateRect(host,0,1);
 WCHAR data[1024];DWORD sz=GetEnvironmentVariableW(W("LOCALAPPDATA"),data,900);
 if(!sz||sz>=900){showError(0xD1500005u);return;}
 const WCHAR*s=W("\\PayForOutlawsWebView");for(unsigned i=0;s[i];i++)data[sz++]=s[i];data[sz]=0;
 LONG hr=CreateCoreWebView2EnvironmentWithOptions(0,data,0,&envHandler);if(hr<0)showError((DWORD)hr);
}
static LRESULT wnd(HWND w,DWORD m,WPARAM wp,LPARAM lp){
 switch(m){
 case WM_PAINT:{PAINTSTRUCT ps;HDC dc=BeginPaint(w,&ps);RECT r;GetClientRect(w,&r);FillRect(dc,&r,darkBrush);
  if(!ready){SetBkMode(dc,1);SetTextColor(dc,RGB(205,205,209));
   HFONT ft=CreateFontW(-15,0,0,0,500,0,0,0,1,0,0,5,0,W("Segoe UI"));HGDIOBJ old=SelectObject(dc,ft);
   RECT label={r.left+18,r.top+(r.bottom-r.top)/2-36,r.right-18,r.bottom};
   const WCHAR*msg=failed?(english?W("Discord widget unavailable."):W("Widget Discord indisponible.")):webview?(english?W("Loading Discord…"):W("Chargement de Discord…")):(english?W("Starting WebView2…"):W("Initialisation de WebView2…"));
   DrawTextW(dc,msg,-1,&label,DT_CENTER|0x10|DT_NOPREFIX);
   if(failed){RECT details={label.left,label.top+34,label.right,label.bottom};DrawTextW(dc,errorCode,-1,&details,DT_CENTER|DT_SINGLELINE|DT_NOPREFIX);}
   SelectObject(dc,old);DeleteObject(ft);
  }EndPaint(w,&ps);return 0;}
 case 5:syncBounds();return 0;
 case 0x800a:english=wp!=0;beginBrowser();syncBounds();if(!ready)InvalidateRect(w,0,1);return 0;
 case 0x113:{DWORD pid=0;if(!IsWindow(parent)||!GetWindowThreadProcessId(parent,&pid)||pid!=parentPid){DestroyWindow(w);return 0;}
  if(!started&&GetParent(w)!=parent&&GetTickCount()-createdAt>18000u){DestroyWindow(w);return 0;}
  beginBrowser();if(started&&!failed&&!ready&&GetTickCount()-startedAt>30000u)showError(0xD1500006u);return 0;}
 case WM_DESTROY:ending=1;KillTimer(w,1);if(controller){((LONG(*)(Obj*))controller->v[24])(controller);objrelease(webview);objrelease(controller);}PostQuitMessage(0);return 0;
 }
 return DefWindowProcW(w,m,wp,lp);
}
static HWND parseParent(void){
 const WCHAR*p=GetCommandLineW();while(*p){if(prefix(p,W("--parent "))){p+=9;ULONG_PTR v=0;int n=0;while(*p>=L'0'&&*p<=L'9'){if(n++>=19)return 0;v=v*10+(unsigned)(*p++-L'0');}if(!n||(*p&&*p!=' '))return 0;return (HWND)v;}p++;}return 0;
}
void entry(void){
 /* Refuse elevated execution even if the helper is launched manually. */
 HANDLE token=0;DWORD elevated=1,n=0;
 if(!OpenProcessToken(GetCurrentProcess(),8,&token))ExitProcess(1);
 BOOL ok=GetTokenInformation(token,20,&elevated,sizeof(elevated),&n);CloseHandle(token);
 if(!ok||elevated)ExitProcess(1);
 parent=parseParent();if(!parent||!IsWindow(parent)||!GetWindowThreadProcessId(parent,&parentPid))ExitProcess(1);
 SetProcessDPIAware();if(CoInitializeEx(0,2)<0)ExitProcess(1);
 HINSTANCE ins=GetModuleHandleW(0);darkBrush=CreateSolidBrush(RGB(30,31,34));
 WNDCLASSEXW wc;zap(&wc,sizeof(wc));wc.cbSize=sizeof(wc);wc.lpfnWndProc=wnd;wc.hInstance=ins;wc.hbrBackground=darkBrush;wc.hCursor=LoadCursorW(0,(const WCHAR*)32512);wc.lpszClassName=WIDGET_CLASS;
 if(!RegisterClassExW(&wc))ExitProcess(1);
 /* Hidden until the elevated parent verifies the process and attaches this window. */
 host=CreateWindowExW(0x80,WIDGET_CLASS,W("Discord"),0x80000000u|WS_CLIPCHILDREN,0,0,350,500,0,0,ins,0);
 if(!host)ExitProcess(1);createdAt=GetTickCount();SetTimer(host,1,700,0);
 bindHandler(&envHandler,envV,&envIID,(void*)onEnvironment);bindHandler(&controllerHandler,ctrV,&ctrIID,(void*)onController);
 bindHandler(&navHandler,navV,&navIID,(void*)onNav);bindHandler(&popupHandler,popupV,&popupIID,(void*)onPopup);bindHandler(&permissionHandler,permV,&permIID,(void*)onPermission);
 bindHandler(&completedHandler,completedV,&completedIID,(void*)onCompleted);bindHandler(&processHandler,processV,&processIID,(void*)onProcessFailed);
 english=(GetUserDefaultUILanguage()&0x3ff)!=0x0c;
 MSG msg;while(GetMessageW(&msg,0,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
 CoUninitialize();ExitProcess(0);
}
