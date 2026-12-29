/* Runs the production session functions against a deterministic, in-memory
   simulation of the Windows filesystem and UI. No actual game is modified. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../app.c"

typedef struct { WCHAR name[N]; unsigned char data[4096]; DWORD n,attr; int exists; } FakeFile;
static FakeFile files[12];
static WCHAR selectedPath[N],selectedCode[128];
static int haveData,failWrite,failBackup,running,failDelete,failMove; static DWORD lastErr,tick; static int messages;
static int ends(const WCHAR *s,const WCHAR *tail){unsigned a=len(s),b=len(tail);return a>=b&&eq(s+a-b,tail);}
static FakeFile *lookup(const WCHAR*p,int create){for(int i=0;i<12;i++)if(files[i].exists&&eq(files[i].name,p))return &files[i];if(create)for(int i=0;i<12;i++)if(!files[i].exists){files[i].exists=1;files[i].n=0;files[i].attr=0x80;strcopy(files[i].name,p,N);return &files[i];}return 0;}
static DWORD mAttr(const WCHAR*p){if(eq(p,W("C:\\Game\\RDR2.exe")))return 0x80;if(eq(p,W("C:\\Game\\x64")))return 0x10;if(eq(p,W("C:\\Game\\x64\\data"))&&haveData)return 0x10;if(lookup(p,0))return lookup(p,0)->attr;lastErr=2;return INVALID_ATTR;}
static BOOL mDir(const WCHAR*p,void*x){(void)x;if(eq(p,W("C:\\Game\\x64\\data"))){haveData=1;return 1;}return 0;}
static DWORD mErr(void){return lastErr;}
static void mSetErr(DWORD e){lastErr=e;}
static BOOL mSetAttr(const WCHAR*p,DWORD v){FakeFile*f=lookup(p,0);if(!f){lastErr=2;return 0;}f->attr=v;return 1;}
static HANDLE mCreate(const WCHAR*p,DWORD access,DWORD share,void*sec,DWORD disposition,DWORD attr,HANDLE t){
 (void)access;(void)share;(void)sec;(void)attr;(void)t;
 if(disposition==CREATE_NEW){if(failWrite||lookup(p,0)){lastErr=5;return INVALID_HANDLE;}FakeFile*f=lookup(p,1);return f?f:INVALID_HANDLE;}
 FakeFile*f=lookup(p,0);if(!f){lastErr=2;return INVALID_HANDLE;}return f;
}
static DWORD mSize(HANDLE h,DWORD*hi){*hi=0;return ((FakeFile*)h)->n;}
static BOOL mRead(HANDLE h,void*b,DWORD n,DWORD*got,void*x){(void)x;FakeFile*f=h;if(n>f->n)return 0;memcpy(b,f->data,n);*got=n;return 1;}
static BOOL mWrite(HANDLE h,const void*b,DWORD n,DWORD*got,void*x){(void)x;FakeFile*f=h;if(n>sizeof(f->data))return 0;memcpy(f->data,b,n);f->n=n;*got=n;return 1;}
static BOOL mClose(HANDLE h){(void)h;return 1;}
static BOOL mCopy(const WCHAR*s,const WCHAR*d,BOOL protect){if(failBackup&&ends(d,W(".pfo-backup"))){lastErr=5;return 0;}FakeFile*f=lookup(s,0),*t=lookup(d,0);if(!f||((t!=0)&&protect))return 0;if(!t)t=lookup(d,1);if(!t)return 0;if(t->attr&1u){lastErr=5;return 0;}memcpy(t->data,f->data,f->n);t->n=f->n;t->attr=f->attr;return 1;}
static BOOL mDelete(const WCHAR*p){FakeFile*f=lookup(p,0);if(!f){lastErr=2;return 0;}if((f->attr&1u)||failDelete){lastErr=5;return 0;}f->exists=0;return 1;}
static BOOL mMove(const WCHAR*s,const WCHAR*d,DWORD flags){(void)flags;if(failMove){lastErr=5;return 0;}if(!mCopy(s,d,0))return 0;lookup(s,0)->exists=0;return 1;}
static DWORD mPid(void){return 123;}
static DWORD mTick(void){return ++tick;}
static HANDLE mSnapshot(DWORD a,DWORD b){(void)a;(void)b;return (HANDLE)10;}
static BOOL mFirst(HANDLE h,PROCESSENTRY32W*p){(void)h;strcopy(p->szExeFile,running?W("RDR2.exe"):W("explorer.exe"),260);return 1;}
static BOOL mNext(HANDLE h,PROCESSENTRY32W*p){(void)h;(void)p;return 0;}
static int mCompare(const WCHAR*a,int al,const WCHAR*b,int bl,BOOL ignore){(void)al;(void)bl;(void)ignore;return eq(a,b)?2:1;}
static int mGet(HWND h,WCHAR*p,int n){strcopy(p,(h==(HWND)I_PATH)?selectedPath:selectedCode,n);return len(p);}
static BOOL mSet(HWND h,const WCHAR*p){if(h==(HWND)I_CODE)strcopy(selectedCode,p,128);return 1;}
static int mMsg(HWND h,const WCHAR*a,const WCHAR*b,DWORD f){(void)h;(void)a;(void)b;messages++;return (f&4)?IDYES:1;}
static BOOL mEnable(HWND h,BOOL b){(void)h;(void)b;return 1;}
static BOOL mInvalidate(HWND h,const RECT*r,BOOL b){(void)h;(void)r;(void)b;return 1;}
static BOOL mSettings(const WCHAR*a,const WCHAR*b,const WCHAR*c,const WCHAR*d){(void)a;(void)b;(void)c;(void)d;return 1;}
DWORD (*GetFileAttributesW)(const WCHAR*)=mAttr; DWORD (*GetLastError)(void)=mErr; void (*SetLastError)(DWORD)=mSetErr; BOOL (*SetFileAttributesW)(const WCHAR*,DWORD)=mSetAttr;
BOOL (*CreateDirectoryW)(const WCHAR*,void*)=mDir;
HANDLE (*CreateFileW)(const WCHAR*,DWORD,DWORD,void*,DWORD,DWORD,HANDLE)=mCreate; DWORD (*GetFileSize)(HANDLE,DWORD*)=mSize;
BOOL (*ReadFile)(HANDLE,void*,DWORD,DWORD*,void*)=mRead; BOOL (*WriteFile)(HANDLE,const void*,DWORD,DWORD*,void*)=mWrite;
BOOL (*CloseHandle)(HANDLE)=mClose; BOOL (*FlushFileBuffers)(HANDLE)=mClose; BOOL (*CopyFileW)(const WCHAR*,const WCHAR*,BOOL)=mCopy;
BOOL (*DeleteFileW)(const WCHAR*)=mDelete; BOOL (*MoveFileExW)(const WCHAR*,const WCHAR*,DWORD)=mMove;
DWORD (*GetCurrentProcessId)(void)=mPid; DWORD (*GetTickCount)(void)=mTick;
HANDLE (*CreateToolhelp32Snapshot)(DWORD,DWORD)=mSnapshot; BOOL (*Process32FirstW)(HANDLE,PROCESSENTRY32W*)=mFirst; BOOL (*Process32NextW)(HANDLE,PROCESSENTRY32W*)=mNext; int (*CompareStringOrdinal)(const WCHAR*,int,const WCHAR*,int,BOOL)=mCompare;
int (*GetWindowTextW)(HWND,WCHAR*,int)=mGet; BOOL (*SetWindowTextW)(HWND,const WCHAR*)=mSet;
int (*MessageBoxW)(HWND,const WCHAR*,const WCHAR*,DWORD)=mMsg;
BOOL (*EnableWindow)(HWND,BOOL)=mEnable; BOOL (*InvalidateRect)(HWND,const RECT*,BOOL)=mInvalidate;
BOOL (*WritePrivateProfileStringW)(const WCHAR*,const WCHAR*,const WCHAR*,const WCHAR*)=mSettings;
static HANDLE mProc(void){return (HANDLE)11;}
static BOOL mToken(HANDLE h,DWORD a,HANDLE*t){*t=(HANDLE)12;return 1;}
static int shellElevated=0,shellPresent=1,envReady=1,spawned=0;
static BOOL mTokenInfo(HANDLE h,DWORD k,void*b,DWORD n,DWORD*r){*(DWORD*)b=(DWORD)shellElevated;*r=4;return 1;}
static HWND mShellWindow(void){return shellPresent?(HWND)80:0;}
static DWORD mShellPid(HWND w,DWORD*p){*p=300;return 1;}
static HANDLE mOpenProc(DWORD access,BOOL inherit,DWORD pid){return pid==300?(HANDLE)14:0;}
static BOOL mDupToken(HANDLE tok,DWORD access,void*sa,DWORD imp,DWORD type,HANDLE*out){assert(type==1&&imp==2);*out=(HANDLE)15;return 1;}
static BOOL mEnv(void**env,HANDLE tok,BOOL inherit){if(!envReady)return 0;*env=(void*)16;return 1;}
static BOOL mDestroyEnv(void*env){return 1;}
static BOOL mSpawn(HANDLE tok,DWORD logon,const WCHAR*app,WCHAR*cmd,DWORD flags,void*env,const WCHAR*dir,STARTUPINFOW*si,PROCESS_INFORMATION*pi){
 assert(!shellElevated&&tok==(HANDLE)15&&logon==1&&flags==0x400&&env==(void*)16);
 assert(eq(app,W("C:\\Game\\PlayRDR2.exe")));assert(eq(cmd,W("\"C:\\Game\\PlayRDR2.exe\"")));assert(eq(dir,W("C:\\Game")));assert(si->cb==sizeof(*si));pi->hThread=(HANDLE)17;pi->hProcess=(HANDLE)18;spawned++;return 1;
}
HWND (*GetShellWindow)(void)=mShellWindow;
DWORD (*GetWindowThreadProcessId)(HWND,DWORD*)=mShellPid;
HANDLE (*OpenProcess)(DWORD,BOOL,DWORD)=mOpenProc;
BOOL (*DuplicateTokenEx)(HANDLE,DWORD,void*,DWORD,DWORD,HANDLE*)=mDupToken;
BOOL (*CreateEnvironmentBlock)(void**,HANDLE,BOOL)=mEnv;BOOL (*DestroyEnvironmentBlock)(void*)=mDestroyEnv;
BOOL (*CreateProcessWithTokenW)(HANDLE,DWORD,const WCHAR*,WCHAR*,DWORD,void*,const WCHAR*,STARTUPINFOW*,PROCESS_INFORMATION*)=mSpawn;
static DWORD mModule(HINSTANCE h,WCHAR*p,DWORD n){return 0;}
static HINSTANCE mShell(HWND h,const WCHAR*v,const WCHAR*f,const WCHAR*a,const WCHAR*d,int show){return 0;}
static HANDLE mMutex(void*p,BOOL b,const WCHAR*n){return (HANDLE)13;}
static void mExit(DWORD e){abort();}
HANDLE (*GetCurrentProcess)(void)=mProc;BOOL (*OpenProcessToken)(HANDLE,DWORD,HANDLE*)=mToken;BOOL (*GetTokenInformation)(HANDLE,DWORD,void*,DWORD,DWORD*)=mTokenInfo;
DWORD (*GetModuleFileNameW)(HINSTANCE,WCHAR*,DWORD)=mModule;HINSTANCE (*ShellExecuteW)(HWND,const WCHAR*,const WCHAR*,const WCHAR*,const WCHAR*,int)=mShell;HANDLE (*CreateMutexW)(void*,BOOL,const WCHAR*)=mMutex;void (*ExitProcess)(DWORD)=mExit;
static const WCHAR *T=W("C:\\Game\\x64\\data\\startup.meta");
static const WCHAR *B=W("C:\\Game\\x64\\data\\startup.meta.pfo-backup");
static const char ORIGINAL[]="unknown user modification\r\n";
static void reset(void){memset(files,0,sizeof(files));haveData=failWrite=failBackup=running=messages=failDelete=failMove=0;strcopy(selectedPath,W("C:\\Game"),N);strcopy(selectedCode,W("Test-Session_123"),128);controls[I_PATH]=(HWND)I_PATH;controls[I_CODE]=(HWND)I_CODE;controls[50]=(HWND)50;}
static void setOriginal(void){haveData=1;FakeFile*f=lookup(T,1);f->n=sizeof(ORIGINAL)-1;memcpy(f->data,ORIGINAL,f->n);}
static void assertPrivate(void){FakeFile*f=lookup(T,0);assert(f);size_t base=template_end-template_start;assert(f->n==base+len(selectedCode));assert(!memcmp(f->data,template_start,base));for(size_t i=0;i<len(selectedCode);i++)assert(f->data[base+i]==selectedCode[i]);WCHAR parsed[128];assert(parseprivate((char*)f->data,f->n,parsed));assert(eq(parsed,selectedCode));}
static void assertOriginal(void){FakeFile*f=lookup(T,0);assert(f&&f->n==sizeof(ORIGINAL)-1&&!memcmp(f->data,ORIGINAL,f->n));}
int main(void){
 assert(codevalid(W("A-Z_0123")));assert(!codevalid(W("")));assert(!codevalid(W("bad code")));assert(!codevalid(W("bad\ncode")));assert(!codevalid(W("é")));
 for(int lang=0;lang<2;lang++){
  english=lang;
  reset();apply();assert(haveData);assertPrivate();assert(!lookup(B,0));publicmode();assert(!lookup(T,0));puts("PASS: create missing data directory, install, recognize, remove");
  reset();apply();strcopy(selectedCode,W("SecondSession"),128);apply();assertPrivate();assert(!lookup(B,0));puts("PASS: replace recognized private code without creating spurious backup");
  reset();setOriginal();apply();assertPrivate();assert(lookup(B,0));publicmode();assertOriginal();assert(!lookup(B,0));puts("PASS: backup and restore unknown original byte-for-byte");
  reset();setOriginal();publicmode();assertOriginal();assert(!lookup(B,0));puts("PASS: public mode does not delete unknown file");
  reset();setOriginal();failBackup=1;apply();assertOriginal();assert(!lookup(B,0));puts("PASS: failed backup prevents overwrite");
  reset();setOriginal();failWrite=1;apply();assertOriginal();assert(lookup(B,0));failWrite=0;apply();assertPrivate();publicmode();assertOriginal();puts("PASS: failed atomic write preserves original and backup, then allows safe retry");
  reset();setOriginal();strcopy(selectedCode,W("invalid code"),128);apply();assertOriginal();assert(!lookup(B,0));puts("PASS: reject invalid code before touching files");
  reset();running=1;apply();assert(!lookup(T,0));assert(!haveData);puts("PASS: reject changes while game running");
  reset();apply();running=1;publicmode();assertPrivate();puts("PASS: reject removal while game running");
  reset();setOriginal();lookup(B,1);apply();assertOriginal();puts("PASS: do not overwrite ambiguous existing backup");
  reset();apply();lookup(T,0)->attr|=1;publicmode();assert(!lookup(T,0));puts("PASS: remove recognized read-only private file");
  reset();apply();lookup(T,0)->attr|=1;failDelete=1;publicmode();assertPrivate();assert(lookup(T,0)->attr&1);puts("PASS: denied delete restores the original read-only attribute");
  reset();setOriginal();lookup(T,0)->attr|=1;apply();assertPrivate();assert(lookup(B,0)->attr&1);publicmode();assertOriginal();assert(lookup(T,0)->attr&1);assert(!lookup(B,0));puts("PASS: preserve original read-only backup and restore its attributes");
  reset();apply();lookup(T,0)->attr|=1;failMove=1;apply();assertPrivate();assert(lookup(T,0)->attr&1);puts("PASS: denied replacement leaves original file and attributes intact");
 }
 puts("All session-operation checks passed in both UI language modes.");
 const WCHAR*gameExe=W("C:\\Game\\PlayRDR2.exe"),*gameDir=W("C:\\Game");
 assert(startAsShell(gameExe,0,gameDir)&&spawned==1);puts("PASS: game launch uses the standard interactive shell token");
 shellElevated=1;assert(!startAsShell(gameExe,0,gameDir)&&spawned==1);puts("PASS: elevated shell token is refused");
 shellElevated=0;envReady=0;assert(!startAsShell(gameExe,0,gameDir)&&spawned==1);puts("PASS: missing user environment prevents unsafe fallback");
 envReady=1;shellPresent=0;assert(!startAsShell(gameExe,0,gameDir)&&spawned==1);puts("PASS: no shell available prevents unsafe fallback");
 return 0;
}
