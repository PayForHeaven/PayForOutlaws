#ifndef PFO_DISCORD_DOCK
#define PFO_DISCORD_DOCK
#define DISCORD_INVITE W("https://discord.gg/x6KA6B2geB")
#define DISCORD_WIDGET_URL W("https://discord.com/widget?id=787953798722486332&theme=dark")
#define DISCORD_CLASS W("PayForOutlawsDiscordWidget141")
#define WIDGET_EXE W("PayForOutlaws-Widget.exe")
#define WIDGET_DLL W("WebView2Loader.dll")
#define WIDGET_TIMER 34
static HWND widgetWindow;
static HANDLE widgetProcess;
static DWORD widgetPid,widgetStarted;
static int widgetFailed;
static void widgetShow(void){
 if(widgetWindow&&IsWindow(widgetWindow)){
  if(view==4&&!languageOpen&&!IsIconic(win)&&IsWindowVisible(win)){
   POINT p={sx(716),sx(117)};
   if(ClientToScreen(win,&p)){
    /* Keep an owned top-level browser host: no cross-integrity reparenting
       of the Chromium surface. Preserve owner-managed Z order and focus. */
    SetWindowPos(widgetWindow,0,p.x,p.y,sx(350),sx(500),0x10|0x04|0x40);
    PostMessageW(widgetWindow,0x800a,(WPARAM)english,0);
   }
  }else ShowWindow(widgetWindow,0);
 }
}
static void widgetClose(void){
 if(widgetWindow&&IsWindow(widgetWindow))PostMessageW(widgetWindow,WM_CLOSE,0,0);
 widgetWindow=0;if(widgetProcess){CloseHandle(widgetProcess);widgetProcess=0;}widgetPid=0;KillTimer(win,WIDGET_TIMER);
}
static void widgetOpen(void){
 if(widgetProcess){widgetShow();return;}widgetFailed=0;
 WCHAR exe[N],folder[N],helper[N],dll[N],args[96],rev[32];DWORD got=GetModuleFileNameW(0,exe,N);
 if(!got||got>=N)goto fail;
 strcopy(folder,exe,N);unsigned n=len(folder);while(n&&folder[n-1]!=L'\\')n--;if(!n)goto fail;folder[n]=0;
 if(!join(helper,folder,WIDGET_EXE,N)||!join(dll,folder,WIDGET_DLL,N)||!file(helper)||!file(dll))goto fail;
 strcopy(args,W("--parent "),COUNT(args));ULONG_PTR id=(ULONG_PTR)win;int i=0;do{rev[i++]=(WCHAR)(L'0'+id%10u);id/=10u;}while(id&&i<31);
 n=len(args);while(i)args[n++]=rev[--i];args[n]=0;
 if(!startAsShellEx(helper,args,folder,&widgetProcess))goto fail;
 widgetPid=GetProcessId(widgetProcess);if(!widgetPid){widgetClose();goto fail;}
 widgetStarted=GetTickCount();SetTimer(win,WIDGET_TIMER,120,0);InvalidateRect(win,0,0);return;
fail:widgetFailed=1;InvalidateRect(win,0,0);
}
static void widgetPoll(void){
 if(!widgetProcess)return;
 if(WaitForSingleObject(widgetProcess,0)==0){widgetClose();widgetFailed=1;if(view==4)InvalidateRect(win,0,0);return;}
 if(widgetWindow&&IsWindow(widgetWindow))return;
 HWND candidate=0;
 while((candidate=FindWindowExW(0,candidate,DISCORD_CLASS,0))!=0){
  DWORD pid=0;GetWindowThreadProcessId(candidate,&pid);if(pid!=widgetPid)continue;
  /* Only attach the exact process we launched with a standard token. The
     helper receives no commands, tokens, file paths or privileges from web content. */
  /* Only assign top-level ownership, never change the window to WS_CHILD.
     The companion creates WebView2 after ownership/visibility is established. */
  SetWindowLongPtrW(candidate,-8,(LONG_PTR)win);
  if(GetParent(candidate)!=win){PostMessageW(candidate,WM_CLOSE,0,0);widgetClose();widgetFailed=1;InvalidateRect(win,0,0);return;}
  widgetWindow=candidate;widgetShow();InvalidateRect(win,0,0);return;
 }
 if(GetTickCount()-widgetStarted>15000u){widgetClose();widgetFailed=1;InvalidateRect(win,0,0);}
}
static void copyDiscord(void){
 const WCHAR*s=DISCORD_INVITE;HGLOBAL m=GlobalAlloc(2,(len(s)+1)*2);if(!m)return;
 void*p=GlobalLock(m);if(!p){GlobalFree(m);return;}copy(p,s,(len(s)+1)*2);GlobalUnlock(m);
 if(!OpenClipboard(win)){GlobalFree(m);say(TR("Presse-papiers occupé.","Clipboard is busy."),MB_ICONWARNING);return;}
 EmptyClipboard();int ok=SetClipboardData(13,m)!=0;if(!ok)GlobalFree(m);CloseClipboard();
 if(ok)say(TR("Lien d'invitation copié.","Invite link copied."),MB_ICONINFORMATION);else say(TR("Impossible de copier le lien.","Unable to copy the link."),MB_ICONWARNING);
}
#endif
