#include "win.h"
#define N 1024
#define COUNT(a) (sizeof(a)/sizeof((a)[0]))
#define W(x) ((const WCHAR*)L##x)
#define TR(fr,en) (english?W(en):W(fr))
#define GEN_READ 0x80000000u
#define GEN_WRITE 0x40000000u
#define OPEN_EXISTING 3
#define CREATE_NEW 1
#define FILE_SHARE_READ 1
#define FILE_ATTRIBUTE_NORMAL 0x80
#define FILE_DIRECTORY 0x10
#define INVALID_ATTR 0xffffffffu
#define MOVE_REPLACE 1
#define MOVE_WRITE_THROUGH 8
#define KEY_READ 0x20019
#define KEY_WRITE 0x20006
#define KEY_WOW64_32KEY 0x200
#define KEY_WOW64_64KEY 0x100
#define REG_SZ 1
#define COLOR_BG RGB(15,15,17)
#define COLOR_PANEL RGB(26,25,27)
#define COLOR_FIELD RGB(35,34,37)
#define COLOR_ACCENT RGB(162,48,42)
#define COLOR_GOLD RGB(219,177,116)
#define COLOR_IVORY RGB(246,236,221)
#define COLOR_MUTED RGB(174,167,158)
#define COLOR_OK RGB(141,196,154)
#define COLOR_WARN RGB(237,182,117)
#define CLASS_NAME W("PayForOutlawsWindow")
#define APP_NAME W("Pay For Outlaws")
#define UNINSTALL_KEY W("Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\PayForOutlaws")
enum {I_LANG=101,I_AUTO,I_BROWSE,I_PATH,I_CODE,I_GENERATE,I_COPY,I_APPLY,I_PUBLIC,I_LAUNCH,I_PROFILE,I_SAVE,I_DEL,I_SETUP,I_UNINSTALL,I_OPEN,I_CHOOSE,I_FR,I_EN,I_NAV_SESSION,I_NAV_PROFILES,I_NAV_GAME,I_USE,I_MINIMIZE,I_CLOSE,I_NAV_HOME,I_CONFIG,I_NAV_DISCORD,I_DISCORD_JOIN,I_DISCORD_COPY,I_DISCORD_WIDGET,I_GITHUB};
static HWND win,controls[180],hoverButton;
static WNDPROC buttonProcs[180];
static HINSTANCE instance;
static HANDLE oneInstance;
static HICON icon,headerIcon;
static HFONT fbody,fbold,ftitle,fsmall,fsection,fhero,feyebrow,fnav,fhome;
static HBRUSH bg,field,panel,accent,border,pressed;
static HDC backdropDC;static HBITMAP backdropImage;static HGDIOBJ backdropOld;static ULONG_PTR gdiToken;
static int english=0,dpi=96,initializing=1,statuskind=0,mode_uninstall=0,view=3,languageOpen=0,adminActive=0,gameConfigured=0,keyboardMode=0;
static WCHAR home[N],ini[N],path[N],target[N],backup[N],work[N],msgbuf[1800],setting[N],profile[128],profiles[12][80],code[128],installed[128],detected[N],store[N],temp[N],exePath[N],installDir[N],appPath[N],shortcut[N],lastStatus[512];
static char filebuf[262144],writebuf[4096];
static WCHAR widebuf[131072];
extern const BYTE template_start[],template_end[],background_start[];
#ifdef SETUP
extern const BYTE payload_start[],payload_end[],widget_payload_start[],widget_payload_end[],loader_payload_start[],loader_payload_end[],license_payload_start[],license_payload_end[];
static int setupDone,setupExisting,setupBusy,setupIssue;
#endif
static void zero(void *p,SIZE_T n){BYTE*b=p;while(n--)*b++=0;}
static void copy(void *d,const void*s,SIZE_T n){BYTE*a=d;const BYTE*b=s;while(n--)*a++=*b++;}
static unsigned len(const WCHAR*s){unsigned n=0;if(s)while(s[n])n++;return n;}
static unsigned slen(const char*s){unsigned n=0;while(s[n])n++;return n;}
static int eq(const WCHAR*a,const WCHAR*b){while(*a&&*b&&*a==*b){a++;b++;}return *a==*b;}
static int ieq(const WCHAR*a,const WCHAR*b){return CompareStringOrdinal(a,-1,b,-1,1)==2;}
static int contains(const WCHAR*s,const WCHAR*q){unsigned m=len(q);for(;*s;s++){unsigned j=0;while(j<m&&s[j]&&s[j]==q[j])j++;if(j==m)return 1;}return !m;}
static int icontains(const WCHAR*s,const WCHAR*q){unsigned m=len(q);for(;*s;s++){unsigned j=0;while(j<m&&s[j])j++;if(j==m&&CompareStringOrdinal(s,m,q,m,1)==2)return 1;}return !m;}
static int strcopy(WCHAR*d,const WCHAR*s,unsigned cap){unsigned i=0;if(!cap)return 0;while(s[i]&&i+1<cap){d[i]=s[i];i++;}d[i]=0;return s[i]==0;}
static int append(WCHAR*d,const WCHAR*s,unsigned cap){unsigned n=len(d);if(n>=cap)return 0;return strcopy(d+n,s,cap-n);}
static int join(WCHAR*d,const WCHAR*a,const WCHAR*b,unsigned cap){if(!strcopy(d,a,cap))return 0;unsigned n=len(d);if(n&&d[n-1]!=L'\\')if(!append(d,W("\\"),cap))return 0;return append(d,b,cap);}
static void number(WCHAR*d,DWORD n){WCHAR rev[16];int i=0;do{rev[i++]=(WCHAR)(L'0'+n%10);n/=10;}while(n);int j=0;while(i)d[j++]=rev[--i];d[j]=0;}
static int dir(const WCHAR*p){DWORD a=GetFileAttributesW(p);return a!=INVALID_ATTR&&(a&FILE_DIRECTORY);}
static int file(const WCHAR*p){DWORD a=GetFileAttributesW(p);return a!=INVALID_ATTR&&!(a&FILE_DIRECTORY);}
static int exists(const WCHAR*p){return GetFileAttributesW(p)!=INVALID_ATTR;}
static void initHome(void){if(SHGetFolderPathW(0,0x1c,0,0,home)!=0)GetEnvironmentVariableW(W("LOCALAPPDATA"),home,N);if(!home[0])GetTempPathW(N,home);append(home,W("\\PayForOutlaws"),N);CreateDirectoryW(home,0);join(ini,home,W("settings.ini"),N);
 if(!file(ini)){HANDLE iniHandle=CreateFileW(ini,GEN_WRITE,0,0,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,0);if(iniHandle!=INVALID_HANDLE){BYTE bom[2]={255,254};DWORD n;WriteFile(iniHandle,bom,2,&n,0);CloseHandle(iniHandle);}}
 GetPrivateProfileStringW(W("General"),W("Language"),W(""),setting,N,ini);english=setting[0]?ieq(setting,W("en")):((GetUserDefaultUILanguage()&0x3ff)!=0x0c);
}
static void saveLocale(void){WritePrivateProfileStringW(W("General"),W("Language"),english?W("en"):W("fr"),ini);}
static int readfile(const WCHAR*p,char*b,DWORD cap,DWORD*n){HANDLE h=CreateFileW(p,GEN_READ,7,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);if(h==INVALID_HANDLE)return 0;DWORD hi=0,sz=GetFileSize(h,&hi);if(sz==0xffffffffu){DWORD e=GetLastError();CloseHandle(h);SetLastError(e);return 0;}if(hi||sz>=cap){CloseHandle(h);SetLastError(223);return 0;}BOOL ok=ReadFile(h,b,sz,n,0);DWORD e=ok?13:GetLastError();CloseHandle(h);if(!ok||*n!=sz){SetLastError(e);return 0;}b[sz]=0;return 1;}
static int writefile(const WCHAR*p,const void*b,DWORD n){HANDLE h=CreateFileW(p,GEN_WRITE,0,0,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,0);if(h==INVALID_HANDLE)return 0;DWORD wr=0;BOOL ok=WriteFile(h,b,n,&wr,0);DWORD e=ok?29:GetLastError();if(ok&&wr==n){ok=FlushFileBuffers(h);if(!ok)e=GetLastError();}else ok=0;CloseHandle(h);if(!ok){DeleteFileW(p);SetLastError(e);}return ok;}
static int maketemp(const WCHAR*p,WCHAR*d){WCHAR num[16];if(!strcopy(d,p,N)||!append(d,W(".pfo.tmp."),N)){SetLastError(206);return 0;}number(num,GetCurrentProcessId());append(d,num,N);append(d,W("."),N);number(num,GetTickCount());if(!append(d,num,N)){SetLastError(206);return 0;}return 1;}
/* Only touch attributes of a specifically confirmed target or a PFO temporary
   file. Never change ACLs, ownership, or arbitrary folders. */
static DWORD writableAttrs(DWORD a){DWORD v=a&~1u;return v?v:FILE_ATTRIBUTE_NORMAL;}
static int clearReadonly(const WCHAR*p,DWORD*old){*old=GetFileAttributesW(p);if(*old==INVALID_ATTR){DWORD e=GetLastError();return e==2||e==3;}if((*old&1u)!=0){return SetFileAttributesW(p,writableAttrs(*old));}return 1;}
static void restoreAttrs(const WCHAR*p,DWORD old){if(old!=INVALID_ATTR&&(old&1u))SetFileAttributesW(p,old);}
static int safeDelete(const WCHAR*p){DWORD old;if(!clearReadonly(p,&old))return 0;if(DeleteFileW(p))return 1;DWORD e=GetLastError();restoreAttrs(p,old);SetLastError(e);return 0;}
static int replaceTemp(const WCHAR*tmp,const WCHAR*dst){DWORD old;if(!clearReadonly(dst,&old)){DWORD e=GetLastError();safeDelete(tmp);SetLastError(e);return 0;}if(MoveFileExW(tmp,dst,MOVE_REPLACE|MOVE_WRITE_THROUGH))return 1;DWORD e=GetLastError();restoreAttrs(dst,old);safeDelete(tmp);SetLastError(e);return 0;}
static int atomicwrite(const WCHAR*p,const void*b,DWORD n){if(!maketemp(p,temp)||!writefile(temp,b,n))return 0;return replaceTemp(temp,p);}
static int atomiccopy(const WCHAR*src,const WCHAR*dst){if(!maketemp(dst,temp)||!CopyFileW(src,temp,1))return 0;return replaceTemp(temp,dst);}
static int validroot(const WCHAR*p){if(!p[0]||len(p)>850)return 0;join(work,p,W("RDR2.exe"),N);if(!file(work)){join(work,p,W("PlayRDR2.exe"),N);if(!file(work))return 0;}join(work,p,W("x64"),N);return dir(work);}
static int codevalid(const WCHAR*s){unsigned n=len(s);if(!n||n>64)return 0;for(unsigned i=0;i<n;i++){WCHAR c=s[i];if(!((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||(c>=L'0'&&c<=L'9')||c==L'-'||c==L'_'))return 0;}return 1;}
static int parseprivate(const char*b,DWORD n,WCHAR*out){unsigned base=(unsigned)(template_end-template_start);if(n<=base||n>base+66)return 0;for(unsigned i=0;i<base;i++)if((BYTE)b[i]!=template_start[i])return 0;while(n>base&&(b[n-1]=='\r'||b[n-1]=='\n'))n--;if(n==base||n-base>64)return 0;for(unsigned i=base;i<n;i++){if((BYTE)b[i]>127||!b[i])return 0;out[i-base]=(WCHAR)b[i];}out[n-base]=0;return codevalid(out);}
static int targetpaths(void){if(!validroot(path))return 0;return join(target,path,W("x64\\data\\startup.meta"),N)&&strcopy(backup,target,N)&&append(backup,W(".pfo-backup"),N);}
/* 0 = absent, 1 = recognized private, 2 = unknown, 3 = unreadable */
static int current(void){DWORD n=0;installed[0]=0;if(!exists(target)){DWORD e=GetLastError();return (e==2||e==3)?0:3;}if(!readfile(target,filebuf,sizeof(filebuf),&n))return 3;return parseprivate(filebuf,n,installed)?1:2;}
static int gameRunning(void){HANDLE h=CreateToolhelp32Snapshot(2,0);if(h==INVALID_HANDLE)return -1;PROCESSENTRY32W pe;zero(&pe,sizeof(pe));pe.dwSize=sizeof(pe);int found=0;if(Process32FirstW(h,&pe)){do{if(ieq(pe.szExeFile,W("RDR2.exe"))||ieq(pe.szExeFile,W("PlayRDR2.exe"))){found=1;break;}}while(Process32NextW(h,&pe));}else found=-1;CloseHandle(h);return found;}
static void say(const WCHAR*s,DWORD iconflag){MessageBoxW(win,s,APP_NAME,MB_OK|iconflag);}
static int ask(const WCHAR*s){return MessageBoxW(win,s,APP_NAME,MB_YESNO|MB_ICONWARNING)==IDYES;}
static int elevated(void){HANDLE token;DWORD v=0,n=0;if(!OpenProcessToken(GetCurrentProcess(),8,&token))return -1;BOOL ok=GetTokenInformation(token,20,&v,sizeof(v),&n);CloseHandle(token);return ok?(v?1:0):-1;}
#ifndef SETUP
static void elevate(void){
 if(!GetModuleFileNameW(0,exePath,N)){say(TR("Impossible de retrouver l'exécutable.","Unable to locate the executable."),MB_ICONERROR);return;}
 if(oneInstance){CloseHandle(oneInstance);oneInstance=0;}
 HINSTANCE r=ShellExecuteW(win,W("runas"),exePath,0,0,1);
 if((ULONG_PTR)r>32){ExitProcess(0);}
 oneInstance=CreateMutexW(0,0,W("Local\\BlackDragons.PayForOutlaws.1"));
 say(TR("La relance administrateur a été annulée ou a échoué. Aucun changement de permissions n'a été imposé.","Administrator restart was cancelled or failed. No permissions were forcibly changed."),MB_ICONWARNING);
}
#endif
static void err(const WCHAR*s){DWORD e=GetLastError();WCHAR n[16];number(n,e);strcopy(msgbuf,s,COUNT(msgbuf));append(msgbuf,TR("\n\nCode Windows : ","\n\nWindows error: "),COUNT(msgbuf));append(msgbuf,n,COUNT(msgbuf));
 if(e==5||e==1314){
  append(msgbuf,TR("\n\nAccès refusé. Le fichier ou son dossier peut être protégé.","\n\nAccess denied. The file or its folder may be protected."),COUNT(msgbuf));
#ifndef SETUP
  if(win&&elevated()==0){append(msgbuf,TR("\n\nRelancer Pay For Outlaws en administrateur ? Vous pourrez ensuite réessayer l'action.","\n\nRestart Pay For Outlaws as administrator? You can then retry the action."),COUNT(msgbuf));if(ask(msgbuf))elevate();return;}
#endif
 }else if(e==32||e==33)append(msgbuf,TR("\n\nLe fichier est utilisé par un autre programme. Fermez le jeu et les applications susceptibles de le verrouiller.","\n\nThe file is in use. Close the game and any programs that may lock it."),COUNT(msgbuf));
 say(msgbuf,MB_ICONERROR);
}
static void status(const WCHAR*s,int kind){strcopy(lastStatus,s,COUNT(lastStatus));statuskind=kind;if(win)InvalidateRect(win,0,0);}
static void readPath(void){GetWindowTextW(controls[I_PATH],path,N);}
static void readCode(void){GetWindowTextW(controls[I_CODE],code,COUNT(code));}
static void refresh(int fill){readPath();gameConfigured=targetpaths();if(controls[I_CONFIG])SetWindowTextW(controls[I_CONFIG],gameConfigured?TR("Configurer la session","Configure session"):TR("Configurer le jeu","Configure game"));if(!gameConfigured){status(TR("Dossier du jeu à configurer.","Game folder not configured."),2);EnableWindow(controls[I_APPLY],0);EnableWindow(controls[I_PUBLIC],0);EnableWindow(controls[I_LAUNCH],0);return;}EnableWindow(controls[I_APPLY],1);EnableWindow(controls[I_PUBLIC],1);EnableWindow(controls[I_LAUNCH],1);
 int s=current();if(s==1){status(TR("Mode privé installé","Private mode installed"),1);if(fill)SetWindowTextW(controls[I_CODE],installed);}
 else if(s==0&&file(backup))status(TR("Sauvegarde présente — restauration disponible.","Backup present — restoration available."),2);
 else if(s==0)status(TR("Mode public · aucun fichier privé détecté","Public mode · no private file detected"),1);
 else status(TR("Fichier non reconnu ou inaccessible","Unrecognized or unreadable file"),2);
 WritePrivateProfileStringW(W("General"),W("GamePath"),path,ini);
}
static int ready(void){readPath();if(!targetpaths()){say(TR("Sélectionnez le dossier contenant RDR2.exe et le dossier x64.","Select the folder containing RDR2.exe and the x64 folder."),MB_ICONWARNING);return 0;}int g=gameRunning();if(g!=0){say(g==1?TR("Fermez complètement Red Dead Redemption 2 avant de modifier la session.","Close Red Dead Redemption 2 completely before changing the session."):TR("Impossible de vérifier les processus du jeu. Réessayez.","Unable to check game processes. Try again."),MB_ICONWARNING);return 0;}return 1;}
static void apply(void){if(!ready())return;readCode();if(!codevalid(code)){say(TR("Le code doit contenir 1 à 64 lettres ASCII, chiffres, tirets ou underscores.","The code must contain 1–64 ASCII letters, numbers, hyphens or underscores."),MB_ICONWARNING);return;}int s=current();if(s==3){err(TR("Impossible de lire le fichier existant. Aucun changement effectué.","Cannot read the existing file. No changes were made."));return;}
 if(s==2){
 int backed=exists(backup);
 if(backed){DWORD a=0,b=0;int same=readfile(target,filebuf,sizeof(filebuf),&a)&&readfile(backup,(char*)widebuf,sizeof(widebuf),&b)&&a==b;if(same)for(DWORD i=0;i<a;i++)if(filebuf[i]!=((char*)widebuf)[i]){same=0;break;}if(!same){say(TR("Une sauvegarde différente existe déjà et le fichier actuel est inconnu. Aucun changement effectué.","A different backup already exists and the current file is unknown. No changes were made."),MB_ICONWARNING);return;}}
 if(!ask(TR("Un startup.meta non reconnu existe. Une copie de sauvegarde sera conservée avant son remplacement. Continuer ?","An unrecognized startup.meta exists. A backup will be kept before replacement. Continue?")))return;
 if(!backed&&!CopyFileW(target,backup,1)){err(TR("Échec de la sauvegarde. Aucun remplacement effectué.","Backup failed. No replacement was made."));return;}}

 if(s==1&&!eq(code,installed)&&!ask(TR("Remplacer le code de la session privée actuelle ?","Replace the current private session code?")))return;
 join(work,path,W("x64\\data"),N);if(!dir(work)&&!CreateDirectoryW(work,0)){err(TR("Impossible de créer x64\\data.","Unable to create x64\\data."));return;}
 DWORD n=(DWORD)(template_end-template_start);copy(writebuf,template_start,n);for(unsigned i=0;code[i];i++)writebuf[n++]=(char)code[i];if(!atomicwrite(target,writebuf,n)){err(TR("Écriture impossible. Vérifiez les permissions du dossier du jeu.","Unable to write. Check the game folder permissions."));refresh(0);return;}refresh(1);say(TR("Session privée installée. Partagez le même code avec vos amis, puis lancez ou redémarrez le jeu.","Private session installed. Share the same code with friends, then start or restart the game."),MB_ICONINFORMATION);}
static void publicmode(void){if(!ready())return;int s=current();if(s==3){err(TR("Impossible de vérifier le fichier actuel. Aucun changement effectué.","Unable to verify the current file. No changes were made."));return;}if(s==2){say(TR("Le fichier actuel n'est pas reconnu. Il ne sera pas supprimé ni remplacé automatiquement.","The current file is unrecognized. It will not be automatically removed or replaced."),MB_ICONWARNING);return;}if(s==0&&!file(backup)){say(TR("Aucun fichier privé à retirer.","There is no private file to remove."),MB_ICONINFORMATION);return;}
 if(file(backup)){if(!ask(TR("Restaurer le startup.meta sauvegardé ? Son contenu peut lui-même modifier le matchmaking.","Restore the backed-up startup.meta? Its contents may themselves modify matchmaking.")))return;if(!atomiccopy(backup,target)){err(TR("Impossible de restaurer la sauvegarde.","Unable to restore the backup."));return;}if(!safeDelete(backup))say(TR("Fichier restauré, mais la copie de sauvegarde reste présente.","File restored, but the backup copy remains."),MB_ICONWARNING);refresh(0);say(TR("Fichier précédent restauré. Redémarrez le jeu.","Previous file restored. Restart the game."),MB_ICONINFORMATION);return;}
 if(!ask(TR("Retirer le startup.meta privé reconnu pour revenir au fonctionnement normal ?","Remove the recognized private startup.meta to return to normal matchmaking?")))return;if(!safeDelete(target)){err(TR("Suppression impossible.","Unable to remove the file."));return;}refresh(0);say(TR("Fichier privé retiré. Redémarrez le jeu.","Private file removed. Restart the game."),MB_ICONINFORMATION);}
static void generate(void){BYTE b[20];const WCHAR*a=W("ABCDEFGHJKLMNPQRSTUVWXYZ23456789");if(BCryptGenRandom(0,b,sizeof(b),2)!=0){say(TR("Génération aléatoire impossible.","Unable to generate a random code."),MB_ICONERROR);return;}for(int i=0;i<20;i++)code[i]=a[b[i]&31];code[20]=0;SetWindowTextW(controls[I_CODE],code);}
static void clipboard(void){readCode();if(!codevalid(code)){say(TR("Saisissez d'abord un code valide.","Enter a valid code first."),MB_ICONWARNING);return;}HGLOBAL m=GlobalAlloc(2,(len(code)+1)*2);if(!m)return;void*p=GlobalLock(m);if(!p){GlobalFree(m);return;}copy(p,code,(len(code)+1)*2);GlobalUnlock(m);if(!OpenClipboard(win)){GlobalFree(m);say(TR("Presse-papiers occupé.","Clipboard is busy."),MB_ICONWARNING);return;}EmptyClipboard();if(!SetClipboardData(13,m))GlobalFree(m);else status(TR("Code de session copié.","Session code copied."),1);CloseClipboard();}
static int regstr(HKEY h,const WCHAR*k,const WCHAR*v,DWORD access,WCHAR*out){HKEY key;DWORD size=N*2,type=0;out[0]=0;if(RegOpenKeyExW(h,k,0,KEY_READ|access,&key))return 0;LONG r=RegQueryValueExW(key,v,0,&type,(BYTE*)out,&size);RegCloseKey(key);out[N-1]=0;return r==0&&(type==1||type==2)&&out[0];}
static int tryroot(const WCHAR*p){if(validroot(p)){strcopy(detected,p,N);return 1;}return 0;}
static int tryjoin(const WCHAR*base,const WCHAR*sub){WCHAR tmp[N];if(join(tmp,base,sub,N))return tryroot(tmp);return 0;}
static int findkey(const WCHAR*k,const WCHAR*v){if(regstr(HKLM,k,v,KEY_WOW64_64KEY,setting)&&tryroot(setting))return 1;if(regstr(HKLM,k,v,KEY_WOW64_32KEY,setting)&&tryroot(setting))return 1;return 0;}
/* Decode quoted Steam/JSON paths, keeping Windows separators. */
static int quotedpath(const char*p,const char*end,WCHAR*out){char utf[2048];unsigned n=0;while(p<end&&*p!='"')p++;if(p>=end)return 0;p++;while(p<end&&*p!='"'&&n+1<sizeof(utf)){if(*p=='\\'&&p+1<end&&p[1]=='\\')p++;utf[n++]=*p++;}if(p>=end||*p!='"'||!n)return 0;utf[n]=0;return MultiByteToWideChar(65001,0,utf,-1,out,N)>0;}
static const char* findascii(const char*b,const char*q){unsigned n=slen(q);for(;*b;b++){unsigned i=0;while(i<n&&b[i]&&b[i]==q[i])i++;if(i==n)return b+n;}return 0;}
static int steamroot(const WCHAR*root){if(tryjoin(root,W("steamapps\\common\\Red Dead Redemption 2")))return 1;WCHAR vdf[N];join(vdf,root,W("steamapps\\libraryfolders.vdf"),N);DWORD n;if(!readfile(vdf,filebuf,sizeof(filebuf),&n))return 0;const char*p=filebuf;while((p=findascii(p,"\"path\""))){if(quotedpath(p,filebuf+n,store)&&tryjoin(store,W("steamapps\\common\\Red Dead Redemption 2")))return 1;}return 0;}
static int autodetect(void){detected[0]=0;
 if(regstr(HKCU,W("Software\\Valve\\Steam"),W("SteamPath"),0,setting)){for(unsigned i=0;setting[i];i++)if(setting[i]==L'/')setting[i]=L'\\';if(steamroot(setting))return 1;}
 if(regstr(HKLM,W("Software\\Valve\\Steam"),W("InstallPath"),KEY_WOW64_32KEY,setting)&&steamroot(setting))return 1;
 if(findkey(W("SOFTWARE\\Rockstar Games\\Red Dead Redemption 2"),W("InstallFolder"))||findkey(W("SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Red Dead Redemption 2"),W("InstallLocation")))return 1;
 if(GetEnvironmentVariableW(W("ProgramData"),setting,N)){join(store,setting,W("Epic\\EpicGamesLauncher\\Data\\Manifests"),N);join(work,store,W("*.item"),N);WIN32_FIND_DATAW f;HANDLE h=FindFirstFileW(work,&f);if(h!=INVALID_HANDLE){do{WCHAR tmp[N];DWORD n;if(join(tmp,store,f.cFileName,N)&&readfile(tmp,filebuf,sizeof(filebuf),&n)){const char*p=findascii(filebuf,"\"InstallLocation\"");if(p&&quotedpath(p,filebuf+n,setting)&&tryroot(setting)){FindClose(h);return 1;}}}while(FindNextFileW(h,&f));FindClose(h);}}
 for(WCHAR drive=L'C';drive<=L'Z';drive++){WCHAR root[4]={drive,L':',L'\\',0};if(!dir(root))continue;if(tryjoin(root,W("Program Files (x86)\\Steam\\steamapps\\common\\Red Dead Redemption 2"))||tryjoin(root,W("SteamLibrary\\steamapps\\common\\Red Dead Redemption 2"))||tryjoin(root,W("Steam\\steamapps\\common\\Red Dead Redemption 2"))||tryjoin(root,W("Program Files\\Rockstar Games\\Red Dead Redemption 2"))||tryjoin(root,W("Program Files\\Epic Games\\RedDeadRedemption2"))||tryjoin(root,W("Epic Games\\RedDeadRedemption2"))||tryjoin(root,W("Games\\Red Dead Redemption 2")))return 1;}
 return 0;}
static void detect(int notify){if(autodetect()){SetWindowTextW(controls[I_PATH],detected);refresh(1);}else if(notify)say(TR("Installation non détectée. Sélectionnez le dossier du jeu manuellement.","Installation not detected. Select the game folder manually."),MB_ICONWARNING);}
static void browse(void){BROWSEINFOW bi;zero(&bi,sizeof(bi));WCHAR disp[260];bi.hwndOwner=win;bi.pszDisplayName=disp;bi.lpszTitle=TR("Sélectionnez le dossier Red Dead Redemption 2","Select the Red Dead Redemption 2 folder");bi.ulFlags=0x41;void*p=SHBrowseForFolderW(&bi);if(p){WCHAR selected[260];if(SHGetPathFromIDListW(p,selected)){SetWindowTextW(controls[I_PATH],selected);refresh(1);}CoTaskMemFree(p);}}
/* Start the game using the normal interactive shell user's token,
   rather than inheriting the launcher's administrator privileges. */
static int startAsShellEx(const WCHAR*exe,const WCHAR*args,const WCHAR*cwd,HANDLE*out){
 if(out)*out=0;
 DWORD pid=0;HWND shell=GetShellWindow();if(!shell)return 0;GetWindowThreadProcessId(shell,&pid);if(!pid)return 0;
 HANDLE proc=OpenProcess(0x1000,0,pid);if(!proc)return 0;HANDLE tok=0,primary=0;
 BOOL ok=OpenProcessToken(proc,0x000b,&tok);CloseHandle(proc);if(!ok)return 0;
 DWORD elev=1,n=0;ok=GetTokenInformation(tok,20,&elev,sizeof(elev),&n);
 if(!ok||elev){CloseHandle(tok);return 0;}
 ok=DuplicateTokenEx(tok,0x02000000,0,2,1,&primary);CloseHandle(tok);if(!ok)return 0;
 WCHAR cmd[2048];if(!strcopy(cmd,W("\""),COUNT(cmd))||!append(cmd,exe,COUNT(cmd))||!append(cmd,W("\""),COUNT(cmd))){CloseHandle(primary);return 0;}
 if(args&&*args){if(!append(cmd,W(" "),COUNT(cmd))||!append(cmd,args,COUNT(cmd))){CloseHandle(primary);return 0;}}
 void*env=0;if(!CreateEnvironmentBlock(&env,primary,0)){CloseHandle(primary);return 0;}DWORD flags=0x400;
 STARTUPINFOW si;PROCESS_INFORMATION pi;zero(&si,sizeof(si));zero(&pi,sizeof(pi));si.cb=sizeof(si);si.dwFlags=1;si.wShowWindow=1;
 ok=CreateProcessWithTokenW(primary,1,exe,cmd,flags,env,cwd,&si,&pi);
 if(env)DestroyEnvironmentBlock(env);CloseHandle(primary);if(ok){CloseHandle(pi.hThread);if(out)*out=pi.hProcess;else CloseHandle(pi.hProcess);}return ok;
}
static int startAsShell(const WCHAR*exe,const WCHAR*args,const WCHAR*cwd){return startAsShellEx(exe,args,cwd,0);}
static int openExternal(const WCHAR*url){
 WCHAR sys[N],explorer[N],args[200];
 if(GetWindowsDirectoryW(sys,N)&&join(explorer,sys,W("explorer.exe"),N)&&strcopy(args,W("\""),COUNT(args))&&append(args,url,COUNT(args))&&append(args,W("\""),COUNT(args))){
  if(elevated()==0){if((ULONG_PTR)ShellExecuteW(win,W("open"),url,0,0,1)>32)return 1;}
  else if(startAsShell(explorer,args,sys))return 1;
 }
 say(TR("Impossible d’ouvrir le navigateur sans élévation. Ouvrez le lien manuellement.","Unable to open the browser without elevation. Open the link manually."),MB_ICONWARNING);return 0;
}
#ifndef SETUP
static int sx(int n);
#include "discord_dock.h"
#endif
static void launch(void){readPath();if(!validroot(path)){say(TR("Configurez le dossier du jeu dans les paramètres.","Configure the game folder in settings."),MB_ICONWARNING);return;}if(gameRunning()==1){say(TR("Le jeu semble déjà lancé.","The game appears to be running."),MB_ICONINFORMATION);return;}
 int ok=0;
 if(icontains(path,W("\\steamapps\\common\\"))){WCHAR sys[N];if(GetWindowsDirectoryW(sys,N)&&join(work,sys,W("explorer.exe"),N))ok=startAsShell(work,W("\"steam://rungameid/1174180\""),sys);}
 else{join(work,path,W("PlayRDR2.exe"),N);if(!file(work))join(work,path,W("RDR2.exe"),N);ok=startAsShell(work,0,path);}
 if(!ok)say(TR("Le jeu n'a pas pu être lancé sans élévation. Lancez-le depuis votre plateforme habituelle.","Unable to launch the game without elevation. Start it from your usual storefront."),MB_ICONWARNING);
}
static int profilevalid(const WCHAR*s){if(!s[0]||len(s)>60)return 0;for(unsigned i=0;s[i];i++)if(s[i]<32||s[i]==L'='||s[i]==L'['||s[i]==L']'||s[i]==L';'||s[i]==L'\r'||s[i]==L'\n')return 0;return 1;}
static void loadprofiles(void){for(int i=0;i<12;i++){WCHAR key[16];number(key,i);GetPrivateProfileStringW(W("Profiles"),key,W(""),profiles[i],80,ini);}}
static int findprofile(const WCHAR*s){for(int i=0;i<12;i++)if(eq(s,profiles[i]))return i;return -1;}
static void selectprofile(void){HMENU menu=CreatePopupMenu();if(!menu)return;int n=0;
 for(int i=0;i<12;i++)if(profiles[i][0]){WCHAR pname[160];unsigned j=0;for(unsigned k=0;profiles[i][k]&&j+2<COUNT(pname);k++){if(profiles[i][k]==L'&')pname[j++]=L'&';pname[j++]=profiles[i][k];}pname[j]=0;AppendMenuW(menu,0,(ULONG_PTR)(i+1),pname);n++;}
 if(!n){DestroyMenu(menu);say(TR("Aucun profil enregistré. Saisissez un nom puis cliquez sur Enregistrer.","No saved profiles. Enter a name, then click Save."),MB_ICONINFORMATION);return;}
 RECT r;GetWindowRect(controls[I_CHOOSE],&r);int sel=TrackPopupMenu(menu,0x100|0x80|2,r.left,r.bottom,0,win,0);DestroyMenu(menu);if(sel<1||sel>12)return;
 int i=sel-1;SetWindowTextW(controls[I_PROFILE],profiles[i]);WCHAR key[16];number(key,i);GetPrivateProfileStringW(W("Codes"),key,W(""),code,COUNT(code),ini);SetWindowTextW(controls[I_CODE],code);
}
static void saveprofile(void){GetWindowTextW(controls[I_PROFILE],profile,COUNT(profile));readCode();if(!profilevalid(profile)||!codevalid(code)){say(TR("Saisissez un nom de profil et un code valide.","Enter a profile name and a valid code."),MB_ICONWARNING);return;}int i=findprofile(profile);if(i<0){for(i=0;i<12;i++)if(!profiles[i][0])break;}else if(!ask(TR("Remplacer ce profil ?","Replace this profile?")))return;if(i==12){say(TR("Limite de 12 profils atteinte.","12-profile limit reached."),MB_ICONWARNING);return;}WCHAR key[16];number(key,i);if(!WritePrivateProfileStringW(W("Profiles"),key,profile,ini)||!WritePrivateProfileStringW(W("Codes"),key,code,ini)){err(TR("Enregistrement impossible.","Unable to save."));return;}loadprofiles();SetWindowTextW(controls[I_PROFILE],profile);status(TR("Profil sauvegardé sur cet ordinateur.","Profile saved on this computer."),1);}
static void delprofile(void){GetWindowTextW(controls[I_PROFILE],profile,COUNT(profile));int i=findprofile(profile);if(i<0||!ask(TR("Supprimer ce profil local ?","Delete this local profile?")))return;WCHAR key[16];number(key,i);WritePrivateProfileStringW(W("Profiles"),key,0,ini);WritePrivateProfileStringW(W("Codes"),key,0,ini);loadprofiles();SetWindowTextW(controls[I_PROFILE],W(""));status(TR("Profil supprimé.","Profile deleted."),1);}
static int sx(int n){return (n*dpi+48)/96;}
static HFONT font(int sz,int weight,const WCHAR*face){return CreateFontW(-sx(sz),0,0,0,weight,0,0,0,1,0,0,5,0,face);}
static HWND control(int id,const WCHAR*cls,const WCHAR*txt,DWORD style,int x,int y,int w,int h,HFONT ft){
 HWND c=CreateWindowExW(0,cls,txt,WS_CHILD|WS_VISIBLE|style,sx(x),sx(y),sx(w),sx(h),win,(HMENU)(ULONG_PTR)id,instance,0);controls[id]=c;SendMessageW(c,WM_SETFONT,(WPARAM)ft,1);return c;}
static HWND label(int id,int x,int y,int w,int h,HFONT f){return control(id,W("STATIC"),W(""),0,x,y,w,h,f);}
static LRESULT buttonProc(HWND h,DWORD m,WPARAM wp,LPARAM lp){
 int id=GetDlgCtrlID(h);
 if(m==0x201&&keyboardMode){keyboardMode=0;HWND f=GetFocus();if(f)InvalidateRect(f,0,0);}
 if(m==0x200&&hoverButton!=h){HWND prev=hoverButton;hoverButton=h;if(prev)InvalidateRect(prev,0,0);TRACKMOUSEEVENT t={sizeof(t),2,h,0};TrackMouseEvent(&t);InvalidateRect(h,0,0);}
 else if(m==0x2a3&&hoverButton==h){hoverButton=0;InvalidateRect(h,0,0);}
 else if(m==0x20){SetCursor(LoadCursorW(0,(const WCHAR*)32649));return 1;}
 WNDPROC prev=(id>=0&&id<180)?buttonProcs[id]:0;
 return prev?CallWindowProcW(prev,h,m,wp,lp):DefWindowProcW(h,m,wp,lp);
}
static HWND button(int id,int x,int y,int w,int h){HWND c=control(id,W("BUTTON"),W(""),WS_TABSTOP|0x0b,x,y,w,h,fbold);if(c)buttonProcs[id]=(WNDPROC)SetWindowLongPtrW(c,-4,(LONG_PTR)buttonProc);return c;}
static void txt(int id,const WCHAR*fr,const WCHAR*en){if(controls[id])SetWindowTextW(controls[id],english?en:fr);}
#define TEXT(id,fr,en) txt(id,W(fr),W(en))
static void place(int id,int x,int y,int w,int h){if(controls[id]){SetWindowPos(controls[id],0,sx(x),sx(y),sx(w),sx(h),0x14);ShowWindow(controls[id],8);}}
static void langMenu(int open){
 languageOpen=open;
 if(controls[I_FR]){if(open){SetWindowPos(controls[I_FR],0,sx(842),sx(76),sx(158),sx(42),0x10);ShowWindow(controls[I_FR],8);SetWindowPos(controls[I_EN],0,sx(842),sx(119),sx(158),sx(42),0x10);ShowWindow(controls[I_EN],8);}else{ShowWindow(controls[I_FR],0);ShowWindow(controls[I_EN],0);}}
#ifndef SETUP
 widgetShow();
#endif
 if(controls[I_LANG])InvalidateRect(controls[I_LANG],0,0);
 InvalidateRect(win,0,0);
}
#ifndef SETUP
static void setView(int v){
 view=v;langMenu(0);
 int hide[]={I_PATH,I_CODE,I_PROFILE,I_AUTO,I_BROWSE,I_GENERATE,I_COPY,I_APPLY,I_PUBLIC,I_LAUNCH,I_CHOOSE,I_SAVE,I_DEL,I_USE,I_CONFIG,I_DISCORD_JOIN,I_DISCORD_COPY,I_DISCORD_WIDGET};
 for(unsigned i=0;i<COUNT(hide);i++)if(controls[hide[i]])ShowWindow(controls[hide[i]],0);
 if(view==3){
  place(I_LAUNCH,144,432,176,46);place(I_CONFIG,336,432,220,46);refresh(0);
 }else if(view==0){
  place(I_CODE,158,325,398,22);
  place(I_GENERATE,582,313,132,46);place(I_COPY,726,313,100,46);
  place(I_APPLY,144,410,238,48);place(I_PUBLIC,394,410,248,48);
  refresh(0);
 }else if(view==1){
  place(I_PROFILE,158,268,355,22);place(I_CHOOSE,536,257,156,44);
  place(I_CODE,158,356,398,22);
  place(I_GENERATE,582,344,132,46);place(I_COPY,726,344,100,46);
  place(I_SAVE,144,433,192,46);place(I_DEL,348,433,170,46);
  place(I_USE,144,499,374,44);status(TR("Les profils sont conservés sur cet ordinateur.","Profiles are saved on this computer."),1);
 }else if(view==4){
  place(I_DISCORD_JOIN,144,337,300,48);place(I_DISCORD_COPY,144,396,300,44);
  place(I_DISCORD_WIDGET,144,451,300,44);
  widgetOpen();
 }else{
  place(I_PATH,158,305,555,22);place(I_BROWSE,144,352,184,42);place(I_AUTO,340,352,248,42);
  refresh(0);
 }
 InvalidateRect(controls[I_NAV_HOME],0,0);InvalidateRect(controls[I_NAV_SESSION],0,0);InvalidateRect(controls[I_NAV_PROFILES],0,0);InvalidateRect(controls[I_NAV_GAME],0,0);InvalidateRect(controls[I_NAV_DISCORD],0,0);
 InvalidateRect(win,0,1);
}
#endif
static void translations(void){
 TEXT(I_GITHUB,"PayForHeaven","PayForHeaven");TEXT(I_MINIMIZE,"Réduire","Minimize");TEXT(I_CLOSE,"Fermer","Close");TEXT(I_LANG,"Français","English");TEXT(I_FR,"Français","Français");TEXT(I_EN,"English","English");
#ifdef SETUP
 SetWindowTextW(controls[I_SETUP],setupDone?TR("Ouvrir Pay For Outlaws","Open Pay For Outlaws"):setupExisting?TR("Mettre à jour","Update"):TR("Installer","Install"));
 TEXT(I_OPEN,"Fermer","Close");
#else
 TEXT(I_NAV_HOME,"Accueil","Home");TEXT(I_NAV_SESSION,"Session","Session");TEXT(I_NAV_PROFILES,"Profils","Profiles");TEXT(I_NAV_GAME,"Réglages","Settings");
 TEXT(I_NAV_DISCORD,"Discord","Discord");
 TEXT(I_DISCORD_JOIN,"Rejoindre le Discord","Join the Discord");
 TEXT(I_DISCORD_COPY,"Copier le lien d’invitation","Copy invite link");
 TEXT(I_DISCORD_WIDGET,"Ouvrir le widget officiel","Open official widget");

 TEXT(I_BROWSE,"Parcourir","Browse");TEXT(I_AUTO,"Détecter automatiquement","Auto-detect");
 TEXT(I_GENERATE,"Générer","Generate");TEXT(I_COPY,"Copier","Copy");
 TEXT(I_APPLY,"Activer le mode privé","Enable private mode");TEXT(I_PUBLIC,"Restaurer le mode public","Restore public mode");
 TEXT(I_CHOOSE,"Choisir  ▾","Choose  ▾");TEXT(I_SAVE,"Enregistrer","Save");TEXT(I_DEL,"Supprimer","Delete");
 TEXT(I_USE,"Utiliser ce code","Use this code");
 TEXT(I_LAUNCH,"▶   JOUER","▶   PLAY");TEXT(I_CONFIG,"Configurer la session","Configure session");
 if(!initializing&&view!=4){if(view!=1)refresh(0);else status(TR("Les profils sont conservés sur cet ordinateur.","Profiles are saved on this computer."),1);}
#endif
 InvalidateRect(win,0,1);
}
static void fill(HDC dc,int x,int y,int w,int h,HBRUSH br){RECT r={sx(x),sx(y),sx(x+w),sx(y+h)};FillRect(dc,&r,br);}
static void drawtext(HDC dc,const WCHAR*t,int x,int y,int w,int h,HFONT ft,DWORD color,DWORD flags){
 RECT r={sx(x),sx(y),sx(x+w),sx(y+h)};SelectObject(dc,ft);SetBkMode(dc,1);SetTextColor(dc,color);DrawTextW(dc,t,-1,&r,flags|DT_NOPREFIX);}
static DWORD argb(DWORD c,unsigned alpha){return (alpha<<24)|((c&255u)<<16)|(c&0xff00u)|((c>>16)&255u);}
static int smoothRound(HDC dc,RECT r,DWORD color,DWORD line,int radius,unsigned alpha){
 if(!gdiToken||r.right-r.left<2||r.bottom-r.top<2)return 0;
 void *g=0,*path=0,*brush=0,*pen=0;int ok=0;
 if(GdipCreateFromHDC(dc,&g)!=0||!g)goto done;
 GdipSetPageUnit(g,2);GdipSetSmoothingMode(g,4);
 if(GdipCreatePath(0,&path)!=0||!path)goto done;
 float x=(float)r.left+0.5f,y=(float)r.top+0.5f,w=(float)(r.right-r.left)-1.0f,h=(float)(r.bottom-r.top)-1.0f,d=(float)sx(radius);
 if(d>w)d=w;if(d>h)d=h;if(d<1.0f)d=1.0f;
 if(GdipAddPathArc(path,x,y,d,d,180.0f,90.0f)!=0||
    GdipAddPathArc(path,x+w-d,y,d,d,270.0f,90.0f)!=0||
    GdipAddPathArc(path,x+w-d,y+h-d,d,d,0.0f,90.0f)!=0||
    GdipAddPathArc(path,x,y+h-d,d,d,90.0f,90.0f)!=0||
    GdipClosePathFigure(path)!=0)goto done;
 if(GdipCreateSolidFill(argb(color,alpha),&brush)!=0||!brush)goto done;
 if(GdipFillPath(g,brush,path)!=0)goto done;
 if(line!=color&&GdipCreatePen1(argb(line,235),1.0f,2,&pen)==0&&pen)GdipDrawPath(g,pen,path);
 ok=1;
done:
 if(pen)GdipDeletePen(pen);if(brush)GdipDeleteBrush(brush);if(path)GdipDeletePath(path);if(g)GdipDeleteGraphics(g);return ok;
}
static void roundAlpha(HDC dc,RECT r,DWORD color,DWORD line,int radius,unsigned alpha){
 if(smoothRound(dc,r,color,line,radius,alpha))return;
 HBRUSH br=CreateSolidBrush(color);HPEN pen=CreatePen(0,1,line);
 HGDIOBJ ob=SelectObject(dc,br),op=SelectObject(dc,pen);
 RoundRect(dc,r.left,r.top,r.right,r.bottom,sx(radius),sx(radius));
 SelectObject(dc,ob);SelectObject(dc,op);DeleteObject(br);DeleteObject(pen);
}
static void roundrect(HDC dc,RECT r,DWORD color,DWORD line,int radius){roundAlpha(dc,r,color,line,radius,255);}
static void box(HDC dc,int x,int y,int w,int h,DWORD color,DWORD line,int radius){RECT r={sx(x),sx(y),sx(x+w),sx(y+h)};roundrect(dc,r,color,line,radius);}
static void input(HDC dc,int id,int x,int y,int w,int h){box(dc,x,y,w,h,COLOR_FIELD,GetFocus()==controls[id]?COLOR_GOLD:RGB(61,56,56),10);}
static void rectcolor(HDC dc,RECT r,DWORD c){HBRUSH b=CreateSolidBrush(c);FillRect(dc,&r,b);DeleteObject(b);}
static void linePx(HDC dc,int x1,int y1,int x2,int y2,int width,DWORD c){HPEN p=CreatePen(0,width,c);HGDIOBJ old=SelectObject(dc,p);MoveToEx(dc,x1,y1,0);LineTo(dc,x2,y2);SelectObject(dc,old);DeleteObject(p);}
static void drawBackRaw(HDC dc,int dx,int dy){BITMAPINFO bmi;zero(&bmi,sizeof(bmi));bmi.bmiHeader.biSize=40;bmi.bmiHeader.biWidth=1032;bmi.bmiHeader.biHeight=-672;bmi.bmiHeader.biPlanes=1;bmi.bmiHeader.biBitCount=24;bmi.bmiHeader.biCompression=0;
 SetStretchBltMode(dc,4);StretchDIBits(dc,sx(88)+dx,dy,sx(1032),sx(672),0,0,1032,672,background_start,&bmi,0,0x00cc0020);
}
static void initBackdrop(void){
 HDC screen=GetDC(0);if(!screen)return;backdropDC=CreateCompatibleDC(screen);backdropImage=CreateCompatibleBitmap(screen,sx(1120),sx(672));ReleaseDC(0,screen);
 if(!backdropDC||!backdropImage){if(backdropImage)DeleteObject(backdropImage);if(backdropDC)DeleteDC(backdropDC);backdropDC=0;backdropImage=0;return;}
 backdropOld=SelectObject(backdropDC,backdropImage);RECT r={0,0,sx(1120),sx(672)};FillRect(backdropDC,&r,bg);drawBackRaw(backdropDC,0,0);fill(backdropDC,0,0,88,672,bg);fill(backdropDC,87,0,1,672,border);fill(backdropDC,88,638,1032,34,bg);
}
static void drawBack(HDC dc){if(backdropDC)BitBlt(dc,0,0,sx(1120),sx(672),backdropDC,0,0,0x00cc0020);else drawBackRaw(dc,0,0);}
static void paintButtonBackdrop(DRAWITEMSTRUCT*d){
 RECT bounds;GetWindowRect(d->hwndItem,&bounds);POINT p={bounds.left,bounds.top};ScreenToClient(win,&p);
 RECT r=d->rcItem;FillRect(d->hDC,&r,bg);
 if(backdropDC){BitBlt(d->hDC,r.left,r.top,r.right-r.left,r.bottom-r.top,backdropDC,p.x+r.left,p.y+r.top,0x00cc0020);}
 else if(p.x>=sx(88))drawBackRaw(d->hDC,-p.x,-p.y);
}
static void drawStatus(HDC dc,int x,int y){
 DWORD c=statuskind==2?COLOR_WARN:statuskind==1?COLOR_OK:COLOR_GOLD;
 RECT dot={sx(x),sx(y+8),sx(x+8),sx(y+16)};roundrect(dc,dot,c,c,10);
 drawtext(dc,lastStatus,x+18,y,600,26,fsmall,c,DT_SINGLELINE|DT_VCENTER);
}
static void drawmain(HDC dc){
 RECT r;GetClientRect(win,&r);FillRect(dc,&r,bg);drawBack(dc);
 fill(dc,0,0,88,672,bg);fill(dc,87,0,1,672,border);
 if(headerIcon)DrawIconEx(dc,sx(8),sx(12),headerIcon,sx(72),sx(72),0,0,3);
 else DrawIconEx(dc,sx(22),sx(24),icon,sx(44),sx(44),0,0,3);
 drawtext(dc,W("PAY FOR OUTLAWS"),121,29,455,28,ftitle,COLOR_IVORY,DT_SINGLELINE|DT_VCENTER);
 drawtext(dc,W("RED DEAD ONLINE"),123,57,320,18,feyebrow,COLOR_GOLD,DT_SINGLELINE|DT_VCENTER);
 fill(dc,88,638,1032,34,bg);
 drawtext(dc,W("by"),120,643,20,25,fsmall,COLOR_MUTED,DT_SINGLELINE|DT_VCENTER);
 drawtext(dc,TR("·  Own par Black Dragons","·  Owned by Black Dragons"),241,643,550,25,fsmall,COLOR_MUTED,DT_SINGLELINE|DT_VCENTER);
 #ifndef SETUP
 RECT adminDot={sx(829),sx(654),sx(835),sx(660)};roundrect(dc,adminDot,adminActive?COLOR_OK:COLOR_WARN,adminActive?COLOR_OK:COLOR_WARN,6);
 drawtext(dc,adminActive?TR("Administrateur","Administrator"):TR("Droits standard","Standard privileges"),843,643,159,25,fsmall,COLOR_MUTED,DT_SINGLELINE|DT_VCENTER);
#endif
 drawtext(dc,W("v1.4.1"),1010,643,80,25,fsmall,COLOR_MUTED,DT_SINGLELINE|DT_VCENTER);
#ifdef SETUP
 drawtext(dc,TR("INSTALLATION","INSTALLATION"),144,125,620,20,feyebrow,COLOR_GOLD,DT_SINGLELINE);
 drawtext(dc,setupDone?TR("Tout est prêt.","You’re ready."):setupExisting?TR("Mettre à jour","Update"):TR("Bienvenue.","Welcome."),141,150,810,68,fhero,COLOR_IVORY,DT_SINGLELINE|DT_VCENTER);
 drawtext(dc,setupDone?TR("Pay For Outlaws est installé.","Pay For Outlaws is installed."):setupExisting?TR("Installez la dernière version, sans perdre vos profils.","Install the latest version without losing your profiles."):TR("Installez Pay For Outlaws pour votre compte Windows.","Install Pay For Outlaws for your Windows account."),144,229,680,38,fbody,COLOR_MUTED,DT_WORDBREAK);
 drawtext(dc,TR("Dossier d'installation","Installation folder"),144,294,630,23,fbold,COLOR_IVORY,DT_SINGLELINE);
 box(dc,144,324,700,49,COLOR_FIELD,RGB(67,56,52),12);
 drawtext(dc,installDir,160,332,670,32,fsmall,COLOR_IVORY,DT_SINGLELINE|DT_VCENTER|0x8000);
 drawtext(dc,TR("Les profils et les fichiers du jeu sont conservés.","Profiles and game files are preserved."),144,387,700,24,fsmall,COLOR_MUTED,DT_SINGLELINE);
 if(lastStatus[0])drawStatus(dc,144,510);
 else drawtext(dc,TR("Raccourcis Bureau et menu Démarrer inclus.","Desktop and Start menu shortcuts included."),144,510,720,28,fsmall,COLOR_MUTED,DT_SINGLELINE|DT_VCENTER);
 drawtext(dc,TR("Le launcher sollicitera les droits administrateur à son ouverture.","The launcher will request administrator privileges when opened."),144,596,785,23,fsmall,COLOR_MUTED,DT_SINGLELINE);
#else
 if(view==3){
  drawtext(dc,TR("Sessions privées","Private sessions"),141,235,680,68,fhome,COLOR_IVORY,DT_SINGLELINE|DT_VCENTER);
  drawtext(dc,TR("VOTRE FAR WEST. VOS RÈGLES.","YOUR WEST. YOUR RULES."),144,307,650,25,fbold,COLOR_GOLD,DT_SINGLELINE);
  drawtext(dc,TR("Créez ou rejoignez votre session privée entre amis.","Create or join your private session with friends."),144,343,680,28,fbody,COLOR_MUTED,DT_SINGLELINE);
  drawStatus(dc,144,389);
  drawtext(dc,TR("Modification non officielle. Certaines activités peuvent être indisponibles.","Unofficial modification. Some activities may be unavailable."),144,601,780,23,fsmall,COLOR_MUTED,DT_SINGLELINE);
 }else if(view==0){
  drawtext(dc,W("RED DEAD ONLINE"),144,122,600,22,feyebrow,COLOR_GOLD,DT_SINGLELINE);
  drawtext(dc,TR("Configurer la session","Configure session"),141,144,770,64,fhero,COLOR_IVORY,DT_SINGLELINE|DT_VCENTER);
  drawtext(dc,TR("Tous les joueurs doivent utiliser exactement le même code.","All players must use exactly the same code."),144,216,675,28,fbody,COLOR_MUTED,DT_SINGLELINE);
  drawStatus(dc,144,256);
  drawtext(dc,TR("Code de session","Session code"),144,284,565,24,fbold,COLOR_IVORY,DT_SINGLELINE);
  input(dc,I_CODE,144,313,424,46);
  drawtext(dc,TR("MODE DE JEU","GAME MODE"),144,378,580,22,feyebrow,COLOR_GOLD,DT_SINGLELINE);
  drawtext(dc,TR("Fermez le jeu avant de modifier la session, puis redémarrez-le.","Close the game before changing the session, then restart it."),144,482,735,24,fsmall,COLOR_MUTED,DT_SINGLELINE);
  drawtext(dc,TR("Modification non officielle : un risque de sanction subsiste.","Unofficial modification: a risk of sanctions remains."),144,601,760,22,fsmall,COLOR_MUTED,DT_SINGLELINE);
 }else if(view==1){
  drawtext(dc,TR("VOS SESSIONS","YOUR SESSIONS"),144,122,600,22,feyebrow,COLOR_GOLD,DT_SINGLELINE);
  drawtext(dc,TR("Profils favoris","Saved profiles"),141,144,710,64,fhero,COLOR_IVORY,DT_SINGLELINE|DT_VCENTER);
  drawtext(dc,TR("Nom du profil","Profile name"),144,228,486,24,fbold,COLOR_IVORY,DT_SINGLELINE);
  input(dc,I_PROFILE,144,257,381,44);
  drawtext(dc,TR("Code de session","Session code"),144,315,486,24,fbold,COLOR_IVORY,DT_SINGLELINE);
  input(dc,I_CODE,144,344,424,46);
  drawStatus(dc,144,565);
 }else if(view==4){
  drawtext(dc,W("DISCORD"),144,142,475,23,feyebrow,COLOR_GOLD,DT_SINGLELINE);
  drawtext(dc,W("Black Dragons"),141,168,550,70,fhero,COLOR_IVORY,DT_SINGLELINE|DT_VCENTER);
  drawtext(dc,TR("Rejoins la communauté, retrouve tes amis et organise tes aventures dans le Far West.","Join the community, find your friends and plan your adventures in the West."),144,253,490,60,fbody,COLOR_MUTED,DT_WORDBREAK);
  drawtext(dc,TR("Lien d’invitation","Invite link"),144,515,470,22,feyebrow,COLOR_MUTED,DT_SINGLELINE);
  drawtext(dc,DISCORD_INVITE,144,541,480,26,fbody,COLOR_GOLD,DT_SINGLELINE|0x8000);
  /* The actual untouched Discord HTML iframe is rendered by the standard-user
     WebView2 companion in an owned window aligned to this 350 × 500 rectangle. */
  RECT slot={sx(716),sx(117),sx(1066),sx(617)};rectcolor(dc,slot,RGB(30,31,34));
  if(!widgetWindow){
   drawtext(dc,widgetFailed?TR("Widget indisponible","Widget unavailable"):TR("Chargement de Discord…","Loading Discord…"),732,300,318,33,fsection,COLOR_IVORY,DT_CENTER|DT_SINGLELINE|DT_VCENTER);
   if(widgetFailed)drawtext(dc,TR("Vérifiez WebView2 ou ouvrez le widget officiel.","Check WebView2 or open the official widget."),732,345,318,62,fsmall,COLOR_MUTED,DT_CENTER|DT_WORDBREAK);
  }
 }else{
  drawtext(dc,TR("CONFIGURATION","CONFIGURATION"),144,122,600,22,feyebrow,COLOR_GOLD,DT_SINGLELINE);
  drawtext(dc,TR("Réglages du jeu","Game settings"),141,144,760,64,fhero,COLOR_IVORY,DT_SINGLELINE|DT_VCENTER);
  drawtext(dc,TR("Sélectionnez le dossier contenant RDR2.exe et x64.","Select the folder containing RDR2.exe and x64."),144,214,670,28,fbody,COLOR_MUTED,DT_SINGLELINE);
  drawtext(dc,TR("Dossier de Red Dead Redemption 2","Red Dead Redemption 2 folder"),144,264,670,24,fbold,COLOR_IVORY,DT_SINGLELINE);
  input(dc,I_PATH,144,293,583,46);
  drawStatus(dc,144,410);
  drawtext(dc,W("Steam  ·  Epic Games  ·  Rockstar Games"),144,451,650,24,fsmall,COLOR_MUTED,DT_SINGLELINE);
 }
#endif
}
static void drawFlag(HDC dc,int x,int y,int w,int h,int en){
 RECT r={x,y,x+w,y+h};int dcState=SaveDC(dc);if(dcState)IntersectClipRect(dc,x,y,x+w,y+h);
 if(!en){RECT a={x,y,x+w/3,y+h},b={x+w/3,y,x+2*w/3,y+h},c={x+2*w/3,y,x+w,y+h};rectcolor(dc,a,RGB(25,63,145));rectcolor(dc,b,RGB(245,245,242));rectcolor(dc,c,RGB(222,47,63));}
 else{
  rectcolor(dc,r,RGB(25,46,99));
  linePx(dc,x+1,y+1,x+w-1,y+h-1,sx(5),RGB(245,245,242));linePx(dc,x+w-1,y+1,x+1,y+h-1,sx(5),RGB(245,245,242));
  linePx(dc,x+1,y+1,x+w-1,y+h-1,sx(2),RGB(196,36,48));linePx(dc,x+w-1,y+1,x+1,y+h-1,sx(2),RGB(196,36,48));
  RECT v={x+w/2-sx(3),y,x+w/2+sx(3),y+h},horiz={x,y+h/2-sx(3),x+w,y+h/2+sx(3)};rectcolor(dc,v,RGB(245,245,242));rectcolor(dc,horiz,RGB(245,245,242));
  v.left=x+w/2-sx(1);v.right=x+w/2+sx(1);horiz.top=y+h/2-sx(1);horiz.bottom=y+h/2+sx(1);rectcolor(dc,v,RGB(196,36,48));rectcolor(dc,horiz,RGB(196,36,48));
 }
 if(dcState)RestoreDC(dc,dcState);
}
static void iconNav(HDC dc,int id,int cx,int cy,DWORD c){
 int a=sx(10),b=sx(7),lw=sx(2);if(lw<1)lw=1;
 if(id==I_NAV_HOME){
  linePx(dc,cx-a,cy-sx(1),cx,cy-a,lw,c);linePx(dc,cx,cy-a,cx+a,cy-sx(1),lw,c);linePx(dc,cx-a+sx(2),cy-sx(2),cx-a+sx(2),cy+a,lw,c);linePx(dc,cx+a-sx(2),cy-sx(2),cx+a-sx(2),cy+a,lw,c);linePx(dc,cx-a+sx(2),cy+a,cx+a-sx(2),cy+a,lw,c);linePx(dc,cx-sx(2),cy+a,cx-sx(2),cy+sx(3),lw,c);linePx(dc,cx+sx(2),cy+sx(3),cx+sx(2),cy+a,lw,c);
 }else if(id==I_NAV_SESSION){
  RECT rr={cx-a,cy-a,cx+a,cy+a};HBRUSH hollow=(HBRUSH)GetStockObject(5);HPEN pen=CreatePen(0,lw,c);HGDIOBJ ob=SelectObject(dc,hollow),op=SelectObject(dc,pen);Ellipse(dc,rr.left,rr.top,rr.right,rr.bottom);Ellipse(dc,cx-sx(3),cy-sx(3),cx+sx(3),cy+sx(3));SelectObject(dc,op);SelectObject(dc,ob);DeleteObject(pen);
  linePx(dc,cx,cy-a-sx(2),cx,cy-a+sx(4),lw,c);linePx(dc,cx-a-sx(2),cy,cx-a+sx(4),cy,lw,c);
 }else if(id==I_NAV_DISCORD){
  RECT rr={cx-sx(11),cy-sx(9),cx+sx(11),cy+sx(7)};
  HBRUSH hollow=(HBRUSH)GetStockObject(5);HPEN pen=CreatePen(0,lw,c);HGDIOBJ ob=SelectObject(dc,hollow),op=SelectObject(dc,pen);
  RoundRect(dc,rr.left,rr.top,rr.right,rr.bottom,sx(9),sx(9));SelectObject(dc,op);SelectObject(dc,ob);DeleteObject(pen);
  linePx(dc,cx-sx(5),cy+sx(6),cx-sx(7),cy+sx(11),lw,c);linePx(dc,cx-sx(7),cy+sx(11),cx+sx(1),cy+sx(6),lw,c);
  for(int d=-4;d<=4;d+=4){RECT dot={cx+sx(d)-1,cy-sx(1),cx+sx(d)+2,cy+sx(2)};rectcolor(dc,dot,c);}
 }else if(id==I_NAV_PROFILES){
  linePx(dc,cx-a,cy-b,cx+a,cy-b,lw,c);linePx(dc,cx-a,cy,cx+a,cy,lw,c);linePx(dc,cx-a,cy+b,cx+a,cy+b,lw,c);
  linePx(dc,cx-a,cy-b,cx-a,cy+b,lw,c);linePx(dc,cx+a,cy-b,cx+a,cy+b,lw,c);
 }else{
  linePx(dc,cx-a,cy-b,cx-sx(2),cy-b,lw,c);linePx(dc,cx-sx(2),cy-b,cx+sx(2),cy-sx(3),lw,c);linePx(dc,cx+sx(2),cy-sx(3),cx+a,cy-sx(3),lw,c);
  linePx(dc,cx-a,cy-b,cx-a,cy+b,lw,c);linePx(dc,cx-a,cy+b,cx+a,cy+b,lw,c);linePx(dc,cx+a,cy+b,cx+a,cy-sx(3),lw,c);
 }
}
static void drawbutton(DRAWITEMSTRUCT*d){
 WCHAR s[160];GetWindowTextW(d->hwndItem,s,COUNT(s));
 DWORD id=d->CtlID;int primary=id==I_APPLY||id==I_SETUP||id==I_SAVE||id==I_LAUNCH;
 int launch=id==I_LAUNCH,lang=id==I_LANG||id==I_FR||id==I_EN,nav=id==I_NAV_HOME||id==I_NAV_SESSION||id==I_NAV_PROFILES||id==I_NAV_GAME||id==I_NAV_DISCORD,down=(d->itemState&1)!=0,disabled=(d->itemState&4)!=0;
 RECT r=d->rcItem;int hover=hoverButton==d->hwndItem&&!disabled;paintButtonBackdrop(d);
 if(id==I_GITHUB){
  rectcolor(d->hDC,r,COLOR_BG);SelectObject(d->hDC,fsmall);SetBkMode(d->hDC,1);SetTextColor(d->hDC,hover?COLOR_IVORY:COLOR_GOLD);
  DrawTextW(d->hDC,s,-1,&r,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);
  if(hover||(keyboardMode&&(d->itemState&16)))linePx(d->hDC,r.left,r.bottom-sx(5),r.right-sx(11),r.bottom-sx(5),1,COLOR_GOLD);
  return;
 }
 if(id==I_MINIMIZE||id==I_CLOSE){
  if(hover){r.right--;r.bottom--;roundAlpha(d->hDC,r,id==I_CLOSE?RGB(143,43,41):RGB(62,45,43),RGB(89,60,55),10,230);}
  int cx=(r.right+r.left)/2,cy=(r.top+r.bottom)/2;DWORD c=COLOR_IVORY;
  if(id==I_MINIMIZE)linePx(d->hDC,cx-sx(5),cy+sx(3),cx+sx(5),cy+sx(3),sx(2),c);
  else{linePx(d->hDC,cx-sx(5),cy-sx(5),cx+sx(5),cy+sx(5),sx(2),c);linePx(d->hDC,cx+sx(5),cy-sx(5),cx-sx(5),cy+sx(5),sx(2),c);}
  return;
 }
 int selected=(id==I_NAV_HOME&&view==3)||(id==I_NAV_SESSION&&view==0)||(id==I_NAV_PROFILES&&view==1)||(id==I_NAV_GAME&&view==2)||(id==I_NAV_DISCORD&&view==4);
 DWORD base=primary?RGB(165,49,43):launch?RGB(55,43,33):lang?RGB(26,23,24):nav?RGB(15,15,17):RGB(31,28,30);
 DWORD line=primary?RGB(196,71,58):launch?RGB(151,115,74):lang?RGB(69,57,51):nav?RGB(15,15,17):RGB(66,57,57);
 DWORD color=nav?(selected?COLOR_GOLD:COLOR_MUTED):COLOR_IVORY;
 if(nav&&selected){base=RGB(37,27,28);line=base;}
 if(hover){base=primary?RGB(192,61,51):nav?RGB(42,34,32):RGB(47,39,39);line=nav?base:RGB(112,82,66);}
 if(down){base=primary?RGB(125,35,32):RGB(55,43,38);line=COLOR_GOLD;}
 if(disabled){base=RGB(31,29,30);line=RGB(45,43,44);color=COLOR_MUTED;}
 if(id==I_DISCORD_JOIN&&!disabled){base=down?RGB(57,66,182):hover?RGB(112,121,244):RGB(88,101,242);line=RGB(126,135,255);}
 if(keyboardMode&&(d->itemState&16))line=COLOR_GOLD;
 r.right--;r.bottom--;if(!nav||selected||hover||(keyboardMode&&(d->itemState&16)))roundAlpha(d->hDC,r,base,line,(id==I_LAUNCH||id==I_CONFIG)?46:nav?14:lang?18:12,primary||nav?255:224);
 SetBkMode(d->hDC,1);SetTextColor(d->hDC,color);
 if(nav){
  if(selected){RECT rail={sx(2),sx(15),sx(5),r.bottom-sx(14)};rectcolor(d->hDC,rail,COLOR_ACCENT);}
  iconNav(d->hDC,id,(r.right-r.left)/2,sx(23),color);
  RECT z={r.left,r.top+sx(42),r.right,r.bottom-sx(3)};SelectObject(d->hDC,fnav);DrawTextW(d->hDC,s,-1,&z,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);
 }else if(lang){
  int en=id==I_EN||(id==I_LANG&&english);int y=(r.bottom-r.top-sx(16))/2;
  drawFlag(d->hDC,sx(13),y,sx(24),sx(16),en);
  RECT z={sx(47),r.top,r.right-sx(24),r.bottom};SelectObject(d->hDC,fbold);DrawTextW(d->hDC,s,-1,&z,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);
  if(id==I_LANG){int cx=r.right-sx(15),cy=(r.bottom-r.top)/2;int dlt=languageOpen?-sx(3):sx(3);linePx(d->hDC,cx-sx(4),cy-dlt,cx,cy+dlt,sx(1),COLOR_GOLD);linePx(d->hDC,cx,cy+dlt,cx+sx(4),cy-dlt,sx(1),COLOR_GOLD);}
  else if((id==I_EN&&english)||(id==I_FR&&!english)){RECT chk={r.right-sx(19),r.top,r.right-sx(4),r.bottom};SetTextColor(d->hDC,COLOR_GOLD);DrawTextW(d->hDC,W("✓"),-1,&chk,DT_CENTER|DT_VCENTER|DT_SINGLELINE);}
 }else{SelectObject(d->hDC,fbold);DrawTextW(d->hDC,s,-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);}
 
}
/* Standard IShellLinkW and IPersistFile interfaces; no shell commands. */
static const GUID CLSID_ShellLink={0x00021401,0,0,{0xc0,0,0,0,0,0,0,0x46}};
static const GUID IID_IShellLinkW={0x000214F9,0,0,{0xc0,0,0,0,0,0,0,0x46}};
static const GUID IID_IPersistFile={0x0000010b,0,0,{0xc0,0,0,0,0,0,0,0x46}};
typedef struct {void **v;} Com;
static int makeLink(const WCHAR*link,const WCHAR*exe,const WCHAR*dirpath){
 Com*sl=0,*pf=0;LONG r=CoCreateInstance(&CLSID_ShellLink,0,1,&IID_IShellLinkW,(void**)&sl);if(r<0||!sl)return 0;
 LONG (*SetPath)(Com*,const WCHAR*)=(void*)sl->v[20];
 LONG (*SetWork)(Com*,const WCHAR*)=(void*)sl->v[9];
 LONG (*SetDesc)(Com*,const WCHAR*)=(void*)sl->v[7];
 LONG (*SetIcon)(Com*,const WCHAR*,int)=(void*)sl->v[17];
 LONG (*QI)(Com*,const GUID*,void**)=(void*)sl->v[0];
 ULONG_PTR (*release)(Com*)=(void*)sl->v[2];
 r=SetPath(sl,exe);if(r>=0)r=SetWork(sl,dirpath);if(r>=0)r=SetDesc(sl,APP_NAME);if(r>=0)r=SetIcon(sl,exe,0);if(r>=0)r=QI(sl,&IID_IPersistFile,(void**)&pf);
 if(r>=0&&pf){LONG (*save)(Com*,const WCHAR*,BOOL)=(void*)pf->v[6];r=save(pf,link,1);((ULONG_PTR(*)(Com*))pf->v[2])(pf);}release(sl);return r>=0;
}
static int installPaths(void){if(SHGetFolderPathW(0,0x1c,0,0,installDir)!=0&&!GetEnvironmentVariableW(W("LOCALAPPDATA"),installDir,N))return 0;if(!append(installDir,W("\\Programs"),N))return 0;CreateDirectoryW(installDir,0);if(!append(installDir,W("\\Pay For Outlaws"),N))return 0;return join(appPath,installDir,W("PayForOutlaws.exe"),N);}
static int regset(HKEY key,const WCHAR*n,const WCHAR*v){return RegSetValueExW(key,n,0,REG_SZ,(const BYTE*)v,(len(v)+1)*2)==0;}
static int registerApp(void){HKEY key;DWORD disp;if(RegCreateKeyExW(HKCU,UNINSTALL_KEY,0,0,0,KEY_WRITE,0,&key,&disp))return 0;
 WCHAR un[N];strcopy(un,W("\""),N);append(un,appPath,N);append(un,W("\" --uninstall"),N);
 int ok=regset(key,W("DisplayName"),APP_NAME)&&regset(key,W("DisplayVersion"),W("1.4.1"))&&regset(key,W("Publisher"),W("Black Dragons / PayForHeaven"))&&regset(key,W("InstallLocation"),installDir)&&regset(key,W("DisplayIcon"),appPath)&&regset(key,W("UninstallString"),un);
 DWORD one=1;RegSetValueExW(key,W("NoModify"),0,4,(BYTE*)&one,4);RegSetValueExW(key,W("NoRepair"),0,4,(BYTE*)&one,4);RegCloseKey(key);return ok;}
static int shortcuts(int install){
 int ok=1;
 if(SHGetFolderPathW(0,0x10,0,0,shortcut)==0&&append(shortcut,W("\\Pay For Outlaws.lnk"),N)){if(install){if(!makeLink(shortcut,appPath,installDir))ok=0;}else if(file(shortcut))DeleteFileW(shortcut);}else ok=0;
 if(SHGetFolderPathW(0,0x02,0,0,shortcut)==0&&append(shortcut,W("\\Pay For Outlaws.lnk"),N)){if(install){if(!makeLink(shortcut,appPath,installDir))ok=0;}else if(file(shortcut))DeleteFileW(shortcut);}else ok=0;
 return ok;
}
#ifdef SETUP
static int installerAppRunning(void){
 HANDLE h=CreateToolhelp32Snapshot(2,0);if(h==INVALID_HANDLE)return 0;
 PROCESSENTRY32W pe;zero(&pe,sizeof(pe));pe.dwSize=sizeof(pe);int found=0;
 if(Process32FirstW(h,&pe)){do{if(ieq(pe.szExeFile,W("PayForOutlaws.exe"))||ieq(pe.szExeFile,W("PayForOutlaws-Widget.exe"))){found=1;break;}}while(Process32NextW(h,&pe));}
 CloseHandle(h);return found;
}
static void setupError(const WCHAR*message){
 DWORD e=GetLastError();WCHAR n[16];number(n,e);strcopy(msgbuf,message,COUNT(msgbuf));append(msgbuf,TR(" (code Windows "," (Windows error "),COUNT(msgbuf));append(msgbuf,n,COUNT(msgbuf));append(msgbuf,W(")"),COUNT(msgbuf));status(msgbuf,2);setupBusy=0;EnableWindow(controls[I_SETUP],1);
}
static int installPiece(const WCHAR*name,const BYTE*data,DWORD size){
 WCHAR dest[N];return join(dest,installDir,name,N)&&atomicwrite(dest,data,size);
}
static void installApp(void){
 if(setupBusy)return;
 if(setupDone){
  HINSTANCE h=ShellExecuteW(win,W("runas"),appPath,0,installDir,1);
  if((ULONG_PTR)h>32)DestroyWindow(win);
  else status(TR("Ouverture annulée ou impossible. Réessayez quand vous voulez.","Launch cancelled or unavailable. Try again when ready."),2);
  return;
 }
 if(installerAppRunning()){status(TR("Fermez le launcher et son widget, puis réessayez.","Close the launcher and its widget, then retry."),2);return;}
 setupBusy=1;EnableWindow(controls[I_SETUP],0);
 if(!installPaths()){setupError(TR("Dossier d’installation indisponible.","Installation folder unavailable."));return;}
 if(!dir(installDir)&&!CreateDirectoryW(installDir,0)){setupError(TR("Impossible de créer le dossier.","Unable to create the folder."));return;}
 status(TR("Installation des composants…","Installing components…"),0);UpdateWindow(win);
 /* Install the dependencies before the main executable; an older launcher
    stays untouched if a dependency cannot be written. */
 if(!installPiece(W("WebView2Loader.dll"),loader_payload_start,(DWORD)(loader_payload_end-loader_payload_start))||
    !installPiece(W("WebView2-LICENSE.txt"),license_payload_start,(DWORD)(license_payload_end-license_payload_start))||
    !installPiece(W("PayForOutlaws-Widget.exe"),widget_payload_start,(DWORD)(widget_payload_end-widget_payload_start))||
    !atomicwrite(appPath,payload_start,(DWORD)(payload_end-payload_start))){
  setupError(TR("Installation bloquée. Fermez les instances ouvertes et réessayez.","Installation blocked. Close open instances and retry."));return;
 }
 saveLocale();int shortcutOK=shortcuts(1),registryOK=registerApp();
 setupDone=1;setupExisting=1;setupBusy=0;setupIssue=!shortcutOK||!registryOK;
 SetWindowTextW(controls[I_SETUP],TR("Ouvrir Pay For Outlaws","Open Pay For Outlaws"));EnableWindow(controls[I_SETUP],1);
 status(setupIssue?TR("Installé. Certains raccourcis n’ont pas pu être créés.","Installed. Some shortcuts or registry entries could not be created."):TR("Installation terminée avec succès.","Installation completed successfully."),setupIssue?2:1);
}

#else
static void uninstallApp(void){
 if(!installPaths()){say(TR("Installation introuvable.","Installation not found."),MB_ICONERROR);return;}
 if(!ask(TR("Désinstaller Pay For Outlaws ? Le startup.meta du jeu et les profils locaux seront conservés. Restaurez le mode public depuis l'application avant de la désinstaller si nécessaire.","Uninstall Pay For Outlaws? The game's startup.meta and local profiles will be kept. Restore public mode from the application before uninstalling if needed.")))return;
 GetModuleFileNameW(0,exePath,N);
 if(!ieq(exePath,appPath)){say(TR("Ce programme n'est pas l'application installée.","This is not the installed application."),MB_ICONERROR);return;}
 /* Rename the running image into a temporary sibling before deleting it. If locked,
    tell the user rather than removing the uninstall entry for a failed uninstall. */
 if(!maketemp(appPath,work)||!MoveFileExW(appPath,work,MOVE_WRITE_THROUGH)){err(TR("Impossible de retirer l'exécutable. Fermez les autres instances, puis réessayez.","Unable to remove the executable. Close other instances and try again."));return;}
 shortcuts(0);RegDeleteTreeW(HKCU,UNINSTALL_KEY);
 const WCHAR*pieces[]={W("PayForOutlaws-Widget.exe"),W("WebView2Loader.dll"),W("WebView2-LICENSE.txt")};
 for(unsigned i=0;i<COUNT(pieces);i++){WCHAR rem[N];if(join(rem,installDir,pieces[i],N)&&file(rem))safeDelete(rem);}
 if(!DeleteFileW(work)){
  say(TR("Désinstallation terminée. Un fichier temporaire peut rester dans le dossier Pay For Outlaws ; vous pouvez le supprimer après avoir fermé ce message.","Uninstallation complete. A temporary file may remain in the Pay For Outlaws folder; you can remove it after closing this message."),MB_ICONINFORMATION);
 }else{RemoveDirectoryW(installDir);say(TR("Pay For Outlaws est désinstallé.","Pay For Outlaws is uninstalled."),MB_ICONINFORMATION);}
}
#endif
static void buildControls(void){
#ifndef SETUP
 button(I_NAV_HOME,8,118,72,64);button(I_NAV_SESSION,8,192,72,64);button(I_NAV_PROFILES,8,266,72,64);button(I_NAV_GAME,8,340,72,64);button(I_NAV_DISCORD,8,552,72,64);
 control(I_PATH,W("EDIT"),W(""),WS_TABSTOP|0x80,148,299,458,22,fbody);
 control(I_CODE,W("EDIT"),W(""),WS_TABSTOP|0x80,148,324,458,22,fbody);SendMessageW(controls[I_CODE],EM_SETLIMITTEXT,64,0);
 control(I_PROFILE,W("EDIT"),W(""),WS_TABSTOP|0x80,148,263,315,22,fbody);SendMessageW(controls[I_PROFILE],EM_SETLIMITTEXT,60,0);
 button(I_BROWSE,134,346,235,42);button(I_AUTO,381,346,239,42);
 button(I_GENERATE,134,371,235,38);button(I_COPY,381,371,239,38);button(I_APPLY,134,430,242,52);button(I_PUBLIC,388,430,232,52);
 button(I_CHOOSE,482,252,138,44);button(I_SAVE,134,452,235,46);button(I_DEL,381,452,239,46);button(I_USE,134,516,486,44);
 button(I_LAUNCH,144,432,176,46);button(I_CONFIG,336,432,220,46);
 button(I_DISCORD_JOIN,144,337,300,48);button(I_DISCORD_COPY,144,396,300,44);button(I_DISCORD_WIDGET,144,451,300,44);
 loadprofiles();GetPrivateProfileStringW(W("General"),W("GamePath"),W(""),path,N,ini);SetWindowTextW(controls[I_PATH],path);
#else
 button(I_SETUP,144,437,298,54);button(I_OPEN,454,437,186,54);setupExisting=installPaths()&&file(appPath);
#endif
 button(I_GITHUB,140,643,101,25);button(I_LANG,842,27,158,44);button(I_FR,842,76,158,42);button(I_EN,842,119,158,42);button(I_MINIMIZE,1026,24,34,36);button(I_CLOSE,1068,24,34,36);ShowWindow(controls[I_FR],0);ShowWindow(controls[I_EN],0);
 translations();initializing=0;
#ifndef SETUP
 readPath();if(!validroot(path))detect(0);else refresh(1);
 readPath();setView(3);
#endif
}
static LRESULT wndproc(HWND h,DWORD m,WPARAM wp,LPARAM lp){
 switch(m){
 case WM_CREATE:win=h;buildControls();return 0;
 case 0x84:{POINT p={(short)(lp&0xffff),(short)((lp>>16)&0xffff)};ScreenToClient(h,&p);if(p.y>=0&&p.y<sx(94)&&p.x>=0&&p.x<sx(820))return 2;return 1;}
 case WM_PAINT:{PAINTSTRUCT ps;HDC dc=BeginPaint(h,&ps);drawmain(dc);EndPaint(h,&ps);return 0;}
 case WM_CTLCOLORSTATIC:{HDC dc=(HDC)wp;SetTextColor(dc,COLOR_IVORY);SetBkColor(dc,COLOR_FIELD);return (LRESULT)field;}
 case WM_CTLCOLOREDIT:case WM_CTLCOLORLISTBOX:{HDC dc=(HDC)wp;SetTextColor(dc,COLOR_IVORY);SetBkColor(dc,COLOR_FIELD);return (LRESULT)field;}
 case WM_DRAWITEM:drawbutton((DRAWITEMSTRUCT*)lp);return 1;
#ifndef SETUP
 case 0x113:if(wp==WIDGET_TIMER){widgetPoll();return 0;}break;
 case 3:case 5:if(widgetWindow)widgetShow();break;
#endif
 case WM_COMMAND:{int id=(int)(wp&0xffff),evt=(int)((wp>>16)&0xffff);if(initializing)return 0;
  if(id==I_GITHUB&&evt==0){openExternal(W("https://github.com/PayForHeaven"));return 0;}
  if(id==I_LANG&&evt==0){langMenu(!languageOpen);return 0;}
  if(id==I_MINIMIZE&&evt==0){langMenu(0);ShowWindow(win,6);return 0;}
  if(id==I_CLOSE&&evt==0){DestroyWindow(win);return 0;}
  if((id==I_FR||id==I_EN)&&evt==0){english=id==I_EN;saveLocale();langMenu(0);translations();return 0;}
  if(languageOpen&&(evt==0||evt==0x100))langMenu(0);
#ifdef SETUP
  if(id==I_SETUP&&evt==0)installApp();else if(id==I_OPEN&&evt==0)DestroyWindow(h);
#else
  if(id==I_PATH&&evt==EN_CHANGE){refresh(0);return 0;}
  if((id==I_PROFILE||id==I_PATH||id==I_CODE)&&(evt==0x100||evt==0x200)){InvalidateRect(win,0,0);return 0;}
  if(evt!=0)return 0;
  switch(id){case I_NAV_HOME:setView(3);break;case I_CONFIG:setView(gameConfigured?0:2);break;case I_NAV_SESSION:setView(0);break;case I_NAV_PROFILES:setView(1);break;case I_NAV_GAME:setView(2);break;case I_NAV_DISCORD:setView(4);break;case I_DISCORD_JOIN:openExternal(DISCORD_INVITE);break;case I_DISCORD_WIDGET:openExternal(DISCORD_WIDGET_URL);break;case I_DISCORD_COPY:copyDiscord();break;case I_USE:setView(0);break;case I_AUTO:detect(1);break;case I_BROWSE:browse();break;case I_GENERATE:generate();break;case I_COPY:clipboard();break;case I_APPLY:apply();break;case I_PUBLIC:publicmode();break;case I_LAUNCH:launch();break;case I_CHOOSE:selectprofile();break;case I_SAVE:saveprofile();break;case I_DEL:delprofile();break;}
#endif
 return 0;}
 case 0x201:keyboardMode=0;if(languageOpen)langMenu(0);break;
 case WM_DESTROY:
#ifndef SETUP
  widgetClose();
#endif
  PostQuitMessage(0);return 0;
 }
 return DefWindowProcW(h,m,wp,lp);
}
void entry(void){
 instance=GetModuleHandleW(0);SetProcessDPIAware();CoInitializeEx(0,2);initHome();
#ifndef SETUP
 adminActive=elevated()==1;
#endif
#ifndef SETUP
 oneInstance=CreateMutexW(0,0,W("Local\\BlackDragons.PayForOutlaws.1"));
 if(oneInstance&&GetLastError()==183){say(TR("Pay For Outlaws est déjà ouvert. Fermez l'autre instance.","Pay For Outlaws is already open. Close the other instance."),MB_ICONINFORMATION);CloseHandle(oneInstance);CoUninitialize();ExitProcess(0);}
 if(contains(GetCommandLineW(),W("--uninstall"))){uninstallApp();CoUninitialize();ExitProcess(0);}
#endif
 HDC dc=GetDC(0);int p=GetDeviceCaps(dc,88);if(p>=72&&p<=288)dpi=p;ReleaseDC(0,dc);
 int maxDpi=(GetSystemMetrics(1)-70)*96/672;
 int maxXDpi=(GetSystemMetrics(0)-24)*96/1120;if(maxXDpi<maxDpi)maxDpi=maxXDpi;if(maxDpi>=60&&dpi>maxDpi)dpi=maxDpi;
 bg=CreateSolidBrush(COLOR_BG);panel=CreateSolidBrush(COLOR_PANEL);field=CreateSolidBrush(COLOR_FIELD);accent=CreateSolidBrush(COLOR_ACCENT);border=CreateSolidBrush(RGB(55,48,47));pressed=CreateSolidBrush(RGB(113,44,37));
 fbody=font(16,400,W("Segoe UI"));fbold=font(14,600,W("Segoe UI"));ftitle=font(19,700,W("Segoe UI"));fsmall=font(13,400,W("Segoe UI"));fsection=font(20,600,W("Segoe UI"));fhero=font(48,700,W("Segoe UI"));feyebrow=font(12,700,W("Segoe UI"));fnav=font(11,600,W("Segoe UI"));fhome=font(49,700,W("Segoe UI"));
 GDIPLUSSTARTUPINPUT gsi;zero(&gsi,sizeof(gsi));gsi.GdiplusVersion=1;if(GdiplusStartup(&gdiToken,&gsi,0)!=0)gdiToken=0;initBackdrop();
 icon=LoadIconW(instance,(const WCHAR*)1);if(!icon)icon=LoadIconW(0,(const WCHAR*)32512); 
 headerIcon=(HICON)LoadImageW(instance,(const WCHAR*)2,1,sx(72),sx(72),0);
 WNDCLASSEXW wc;zero(&wc,sizeof(wc));wc.cbSize=sizeof(wc);wc.lpfnWndProc=wndproc;wc.hInstance=instance;wc.hIcon=icon;wc.hIconSm=icon;wc.hCursor=LoadCursorW(0,(const WCHAR*)32512);wc.hbrBackground=bg;wc.lpszClassName=CLASS_NAME;
 if(!RegisterClassExW(&wc)){say(W("Could not register the application window."),MB_ICONERROR);ExitProcess(1);}
 DWORD style=0x80000000u|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN;
#ifdef SETUP
 RECT r={0,0,sx(1120),sx(672)};
 const WCHAR*title=W("Pay For Outlaws — Setup / Installation");
#else
 RECT r={0,0,sx(1120),sx(672)};
 const WCHAR*title=APP_NAME;
#endif
 AdjustWindowRectEx(&r,style,0,0x40000);int w=r.right-r.left,h=r.bottom-r.top,x=(GetSystemMetrics(0)-w)/2,y=(GetSystemMetrics(1)-h)/2;if(x<0)x=0;if(y<0)y=0;
 HWND hWnd=CreateWindowExW(0x40000,CLASS_NAME,title,style,x,y,w,h,0,0,instance,0);
 if(!hWnd){say(W("Could not create the application window."),MB_ICONERROR);ExitProcess(1);}DWORD dark=1;if(DwmSetWindowAttribute(hWnd,20,&dark,sizeof(dark))<0)DwmSetWindowAttribute(hWnd,19,&dark,sizeof(dark));DWORD corners=2;DwmSetWindowAttribute(hWnd,33,&corners,sizeof(corners));ShowWindow(hWnd,1);UpdateWindow(hWnd);
 MSG msg;while(GetMessageW(&msg,0,0,0)>0){if(msg.message==WM_KEYDOWN&&!keyboardMode){keyboardMode=1;HWND f=GetFocus();if(f)InvalidateRect(f,0,0);}if(languageOpen&&msg.message==WM_KEYDOWN&&msg.wParam==27){langMenu(0);continue;}if(!IsDialogMessageW(hWnd,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}}
 if(backdropDC){SelectObject(backdropDC,backdropOld);DeleteObject(backdropImage);DeleteDC(backdropDC);}if(gdiToken)GdiplusShutdown(gdiToken);CoUninitialize();ExitProcess(0);
}
