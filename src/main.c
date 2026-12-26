// Plasma Lab: a tiny Win32 host that slips a pixel canvas between the wallpaper and the desktop icons.
#define COBJMACROS
#define INITGUID
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <exdisp.h>
#include <servprov.h>
#include <stdio.h>
#include "engine.h"
#define CLS L"PlasmaLabHost"
#define VIEW L"PlasmaLabView"
#ifndef FORCEVIS
#define FORCEVIS 0 // 1: keep animating while covered, for measuring
#endif
#define WM_TRAY (WM_APP+1)
#define WM_DO   (WM_APP+2)
enum { M_SCENE=50, M_LIGHT=100,M_PAUSE,M_TIDY,M_RESTORE,M_AUTO,M_AUTOON,M_QUIT };
static const GUID SID_TLB={0x4C96BE40,0x915C,0x11CF,{0x99,0xD3,0x00,0xAA,0x00,0x4A,0xE8,0x37}};
static HINSTANCE hi; static HWND host,view,progman,defview; static HDC mdc; static HBITMAP dib; static u32 th[W/16*(H/16)]; static float reveal=1; static int scale=4,cropy,sw,sh,paused,dispoff,quit; static UINT wmTask; static HICON ico; static HPOWERNOTIFY hpn;

// ---- desktop icons (runs only in a short-lived helper process, so the wallpaper never loads COM) ----
static IFolderView2* deskview(void){ IShellWindows*s=0; IDispatch*d=0; IServiceProvider*p=0; IShellBrowser*b=0; IShellView*v=0; IFolderView2*f=0; VARIANT a={0},e={0}; long h; a.vt=VT_I4; a.lVal=CSIDL_DESKTOP;
 if(SUCCEEDED(CoCreateInstance(&CLSID_ShellWindows,0,CLSCTX_ALL,&IID_IShellWindows,(void**)&s))){ IShellWindows_FindWindowSW(s,&a,&e,SWC_DESKTOP,&h,SWFO_NEEDDISPATCH,&d); IShellWindows_Release(s); }
 if(d){ IDispatch_QueryInterface(d,&IID_IServiceProvider,(void**)&p); IDispatch_Release(d); } if(p){ IServiceProvider_QueryService(p,&SID_TLB,&IID_IShellBrowser,(void**)&b); IServiceProvider_Release(p); }
 if(b){ IShellBrowser_QueryActiveShellView(b,&v); IShellBrowser_Release(b); } if(v){ IShellView_QueryInterface(v,&IID_IFolderView2,(void**)&f); IShellView_Release(v); } return f; }
static void backup_path(wchar_t*p){ GetModuleFileNameW(0,p,MAX_PATH); wchar_t*e=wcsrchr(p,L'\\'); lstrcpyW(e?e+1:p,L"icon_positions_backup.txt"); }
static void tidy(int restore){ IFolderView2*f=deskview(); if(!f)return; IShellFolder*sf=0; int n=0; POINT sp={0}; IFolderView2_GetFolder(f,&IID_IShellFolder,(void**)&sf); IFolderView2_ItemCount(f,SVGIO_ALLVIEW,&n); IFolderView2_GetSpacing(f,&sp); wchar_t bp[MAX_PATH]; backup_path(bp);
 if(!sf||n<=0||n>400||!sp.x){ if(sf)IShellFolder_Release(sf); IFolderView2_Release(f); return; }
 LPITEMIDLIST*id=(LPITEMIDLIST*)LocalAlloc(LPTR,n*sizeof*id); POINT*pos=(POINT*)LocalAlloc(LPTR,n*sizeof*pos); int*dir=(int*)LocalAlloc(LPTR,n*sizeof*dir); int minx=99999,miny=99999;
 for(int i=0;i<n;i++){ IFolderView2_Item(f,i,&id[i]); IFolderView2_GetItemPosition(f,id[i],&pos[i]); SFGAOF a=SFGAO_FOLDER|SFGAO_STREAM|SFGAO_FILESYSTEM; LPCITEMIDLIST c=id[i]; IShellFolder_GetAttributesOf(sf,1,&c,&a); dir[i]=(a&SFGAO_FOLDER)&&(a&SFGAO_FILESYSTEM)&&!(a&SFGAO_STREAM); if(pos[i].x%sp.x<minx)minx=pos[i].x%sp.x; if(pos[i].y%sp.y<miny)miny=pos[i].y%sp.y; }
 #define NAME(i,b) { STRRET r; b[0]=0; if(SUCCEEDED(IShellFolder_GetDisplayNameOf(sf,id[i],SHGDN_FORPARSING,&r)))StrRetToBufW(&r,id[i],b,600); }
 #define MOVE(i,X,Y) { POINT q={X,Y}; LPCITEMIDLIST c=id[i]; if(q.x!=pos[i].x||q.y!=pos[i].y)IFolderView2_SelectAndPositionItems(f,1,&c,&q,SVSI_POSITIONITEM); }
 wchar_t nm[600];
 if(restore){ FILE*o=_wfopen(bp,L"r, ccs=UTF-8"); if(o){ wchar_t ln[700]; while(fgetws(ln,700,o)){ int x,y,k=0; if(swscanf_s(ln,L"%d\t%d\t%n",&x,&y,&k)<2||!k)continue; ln[wcscspn(ln,L"\r\n")]=0; for(int i=0;i<n;i++){ NAME(i,nm) if(!wcscmp(nm,ln+k)){ MOVE(i,x,y) break; } } } fclose(o); DeleteFileW(bp); } }
 else { if(GetFileAttributesW(bp)==INVALID_FILE_ATTRIBUTES){ FILE*o=_wfopen(bp,L"w, ccs=UTF-8"); if(!o)goto done; for(int i=0;i<n;i++){ NAME(i,nm) fwprintf(o,L"%d\t%d\t%s\n",pos[i].x,pos[i].y,nm); } fclose(o); }
  static u8 used[64][64]; ZeroMemory(used,sizeof used); int fr0=grid.frow, R=grid.rows;
  #define COL(i) ((pos[i].x)/sp.x)
  #define ROW(i) ((pos[i].y)/sp.y)
  for(int i=0;i<n;i++)if(!dir[i]&&COL(i)<grid.acol&&ROW(i)<R)used[COL(i)][ROW(i)]=1;
  for(int i=0;i<n;i++)if(!dir[i]&&!(COL(i)<grid.acol&&ROW(i)<R)){ for(int c=0;c<grid.acol;c++)for(int r=0;r<R;r++)if(!used[c][r]){ used[c][r]=1; MOVE(i,minx+c*sp.x,miny+r*sp.y) goto nx; } nx:; }
  int slot=0,cap=grid.fcols*(R-fr0); for(int i=0;i<n;i++)if(dir[i]&&slot<cap){ MOVE(i,minx+(grid.fcol+slot%grid.fcols)*sp.x,miny+(fr0+slot/grid.fcols)*sp.y) slot++; } }
done: for(int i=0;i<n;i++)CoTaskMemFree(id[i]); LocalFree(id);LocalFree(pos);LocalFree(dir); IShellFolder_Release(sf); IFolderView2_Release(f); }

// ---- layout and attachment -------------------------------------------------
static int ready,tries; // at sign-in we may start before the desktop does: keep retrying
static BOOL CALLBACK findd(HWND h,LPARAM l){ HWND d=FindWindowExW(h,0,L"SHELLDLL_DefView",0); if(d)*(HWND*)l=d; return !d; }
static void measure(void){ ready=0; sw=GetSystemMetrics(SM_CXSCREEN); sh=GetSystemMetrics(SM_CYSCREEN); int a=(sw+W-1)/W,b=(sh+H-1)/H; scale=a>b?a:b; cropy=H-(sh+scale-1)/scale; RECT wa; SystemParametersInfoW(SPI_GETWORKAREA,0,&wa,0);
 POINT sp={115*sw/2560,147*sw/2560}; int oy=2; HWND d=0; EnumWindows(findd,(LPARAM)&d); HWND lv=d?FindWindowExW(d,0,L"SysListView32",0):0; DWORD_PTR r=0; if(lv&&SendMessageTimeoutW(lv,0x1033/*LVM_GETITEMSPACING*/,0,0,SMTO_ABORTIFHUNG,1000,&r)&&LOWORD(r)>20&&HIWORD(r)>20){ ready=1; sp.x=LOWORD(r); sp.y=HIWORD(r); }
 grid.cw=(float)sp.x/scale; grid.ch=(float)sp.y/scale; grid.ox=0; grid.oy=cropy+(float)oy/scale; grid.rows=(wa.bottom-oy)/sp.y; if(grid.rows<6)grid.rows=6; grid.acol=2; grid.fcol=3; grid.fcols=2; grid.frow=grid.rows-5; }
static BOOL CALLBACK findw(HWND h,LPARAM l){ if(FindWindowExW(h,0,L"SHELLDLL_DefView",0))*(HWND*)l=FindWindowExW(0,h,L"WorkerW",0); return 1; }
static void place(void){ if(GetParent(view)==progman&&GetWindow(defview,GW_HWNDNEXT)!=view)SetWindowPos(view,defview,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE); }
static void attach(void){ if(view&&IsWindow(view))DestroyWindow(view); view=0; progman=FindWindowW(L"Progman",0); if(!progman)return; HWND par=progman;
 defview=FindWindowExW(progman,0,L"SHELLDLL_DefView",0); int raised=(GetWindowLongW(progman,GWL_EXSTYLE)&WS_EX_NOREDIRECTIONBITMAP)!=0;
 if(!(defview&&raised)){ DWORD_PTR r; SendMessageTimeoutW(progman,0x052C,0xD,1,SMTO_NORMAL,1000,&r); HWND w=0; EnumWindows(findw,(LPARAM)&w); if(w)par=w; defview=FindWindowExW(progman,0,L"SHELLDLL_DefView",0); }
 POINT o={0,0}; ScreenToClient(par,&o); view=CreateWindowExW(WS_EX_LAYERED|WS_EX_NOACTIVATE,VIEW,0,WS_CHILD,o.x,o.y,sw,sh,par,0,hi,0); if(!view)return; SetLayeredWindowAttributes(view,0,255,LWA_ALPHA); if(defview&&GetParent(defview)==par)SetWindowPos(view,defview,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE); ShowWindow(view,SW_SHOWNA); }
static u32 tilehash(int tx,int ty){ u32 h=2166136261u; for(int y=0;y<16;y++){ const u32*p=(const u32*)(fr+(ty+y)*W+tx); for(int i=0;i<4;i++)h=(h^p[i])*16777619u, h^=h>>15; } return h|1; }
static void present(int all){ HDC dc=0; if(all)ZeroMemory(th,sizeof th); for(int ty=0;ty<H;ty+=16)for(int tx=0;tx<W;){ int run=0; while(tx+run<W){ int k=ty/16*(W/16)+(tx+run)/16; if(reveal<1&&(hash(k*977+5)&255)>reveal*256){ th[k]=0; break; } u32 h=tilehash(tx+run,ty); if(h==th[k])break; th[k]=h; run+=16; } if(!run){tx+=16;continue;}
   if(!dc){ if(!view||!(dc=GetDC(view))){ ZeroMemory(th,sizeof th); return; } SetStretchBltMode(dc,COLORONCOLOR); } StretchBlt(dc,tx*scale,(ty-cropy)*scale,run*scale,16*scale,mdc,tx,ty,run,16,SRCCOPY); tx+=run; } if(dc)ReleaseDC(view,dc); }
#define KEY L"Software\\PlasmaLab"
static HICON mkicon(void); static void tray(int op);
static ULONGLONG trim; // when to hand unused pages back: shortly after start, a menu or a scene switch
static int once; // draw one frame even while covered or paused, so a switch never shows the old room
static void go(int n){ scene_enter(n); once=1; DWORD v=cur; RegSetKeyValueW(HKEY_CURRENT_USER,KEY,L"Scene",REG_DWORD,&v,4); reveal=0; trim=GetTickCount64()+3000; HICON o=ico; ico=mkicon(); tray(NIM_MODIFY); if(o)DestroyIcon(o); }
static void rebuild(void){ measure(); attach(); scene_enter(cur); reveal=1; u32 p[256]; scene_palette(p); scene_draw(); SetDIBColorTable(mdc,0,256,(RGBQUAD*)p); present(1); if((!view||!ready||!defview)&&tries++<60)SetTimer(host,1,2000,0); }

// ---- tray --------------------------------------------------------------------
static const wchar_t*const names[NSCENE]={L"高能物理實驗室",L"望遠鏡控制中心",L"超級電腦機房",L"核電廠控制室"};
static HICON mkicon(void){ u32 px_[32*32]; for(int y=0;y<32;y++)for(int x=0;x<32;x++){ int gx=x/2,gy=y/2,a=gx*2-15,b=gy*2-15,d=a*a+b*b; u32 c=0;
  if(cur==0){ float t=atan2f((float)b,(float)a)*1.27324f-.5f; t-=floorf(t+.5f); if(d<235)c=0xff1f2f48; if(d<225&&fabsf(t)*sqrtf((float)d)<3.2f)c=d>150?0xffe3ecee:0xffe9a53e; if(d<92)c=0xffadbcca; if(d<76)c=0xffa6343b; if(d<30)c=0xffe9a53e; if(d<12)c=0xffd8fbff; }
  else if(cur==1){ if(gy<11&&d<200)c=(gx+gy<12)?0xffe3ecee:0xffadbcca; if(gy<11&&d<200&&gx>7&&gx<11&&gy<9)c=0xff1c2e68; if(gy>=11&&gy<14&&gx>1&&gx<14)c=0xffe9a53e; if(gy==13&&gx>1&&gx<14)c=0xffb8662a; }
  else if(cur==2){ if(gx>1&&gx<14&&gy>0){ c=0xff38445d; if(gx==2||gx==13||gy==1||gy==15)c=0xffadbcca; else if(gy%4==2)c=0xff151a2b; else if(gy%4==3)c=gx%3==1?0xff3ca56b:gx%3==2?0xff8fd8ef:0xff151a2b; } }
  else { if(d<235)c=0xff1c2e68; if(d<200)c=0xff0a1a44; float t=atan2f((float)b,(float)a)+3.1416f*1.5f; int s=(int)(t/1.0472f+.5f)&1; if(d<170&&d>30&&!s)c=0xff43c6ff; if(d<14)c=0xffd8fbff; }
  px_[y*32+x]=c; }
 u8 z[128]={0}; ICONINFO ii={1,0,0,CreateBitmap(32,32,1,1,z),CreateBitmap(32,32,1,32,px_)}; HICON h=CreateIconIndirect(&ii); DeleteObject(ii.hbmMask);DeleteObject(ii.hbmColor); return h; }
static void tray(int op){ NOTIFYICONDATAW n={sizeof n}; n.hWnd=host;n.uID=1;n.uFlags=NIF_MESSAGE|NIF_ICON|NIF_TIP;n.uCallbackMessage=WM_TRAY;n.hIcon=ico; lstrcpyW(n.szTip,names[cur]); Shell_NotifyIconW(op,&n); }
#define RUNK L"Software\\Microsoft\\Windows\\CurrentVersion\\Run"
static int autorun(int set){ wchar_t v[MAX_PATH+2]; DWORD n=sizeof v; int on=RegGetValueW(HKEY_CURRENT_USER,RUNK,L"PlasmaLab",RRF_RT_REG_SZ,0,v,&n)==0; if(set){ if(on&&set==1)RegDeleteKeyValueW(HKEY_CURRENT_USER,RUNK,L"PlasmaLab"); else { wchar_t p[MAX_PATH]; GetModuleFileNameW(0,p,MAX_PATH); wsprintfW(v,L"\"%s\"",p); RegSetKeyValueW(HKEY_CURRENT_USER,RUNK,L"PlasmaLab",REG_SZ,v,(lstrlenW(v)+1)*2); } } return on; }
static void helper(const wchar_t*a){ wchar_t p[MAX_PATH],c[MAX_PATH+20]; GetModuleFileNameW(0,p,MAX_PATH); wsprintfW(c,L"\"%s\" %s",p,a); STARTUPINFOW si={sizeof si}; PROCESS_INFORMATION pi; if(CreateProcessW(p,c,0,0,0,0,0,0,&si,&pi)){ CloseHandle(pi.hThread); CloseHandle(pi.hProcess); } }
static void menu(void){ wchar_t bp[MAX_PATH]; backup_path(bp); HMENU m=CreatePopupMenu(); for(int i=0;i<NSCENE;i++)AppendMenuW(m,i==cur?MF_CHECKED:0,M_SCENE+i,names[i]); CheckMenuRadioItem(m,M_SCENE,M_SCENE+NSCENE-1,M_SCENE+cur,MF_BYCOMMAND); AppendMenuW(m,MF_SEPARATOR,0,0); AppendMenuW(m,0,M_LIGHT,lights?L"關燈":L"開燈"); AppendMenuW(m,paused?MF_CHECKED:0,M_PAUSE,L"暫停動畫"); AppendMenuW(m,MF_SEPARATOR,0,0); AppendMenuW(m,0,M_TIDY,L"把圖示收進櫃子"); AppendMenuW(m,GetFileAttributesW(bp)==INVALID_FILE_ATTRIBUTES?MF_GRAYED:0,M_RESTORE,L"還原圖示原本位置"); AppendMenuW(m,MF_SEPARATOR,0,0); AppendMenuW(m,autorun(0)?MF_CHECKED:0,M_AUTO,L"開機時自動啟動"); AppendMenuW(m,0,M_QUIT,L"結束"); POINT p; GetCursorPos(&p); SetForegroundWindow(host); TrackPopupMenu(m,TPM_RIGHTBUTTON,p.x,p.y,0,host,0); DestroyMenu(m); }
static LRESULT CALLBACK vproc(HWND h,UINT m,WPARAM w,LPARAM l){ if(m==WM_PAINT){ PAINTSTRUCT ps; HDC d=BeginPaint(h,&ps); SetStretchBltMode(d,COLORONCOLOR); StretchBlt(d,0,-cropy*scale,W*scale,H*scale,mdc,0,0,W,H,SRCCOPY); EndPaint(h,&ps); return 0; } if(m==WM_ERASEBKGND)return 1; if(m==WM_NCHITTEST)return HTTRANSPARENT; return DefWindowProcW(h,m,w,l); }
static LRESULT CALLBACK hproc(HWND h,UINT m,WPARAM w,LPARAM l){ if(m==wmTask&&wmTask){ tray(NIM_ADD); SetTimer(h,1,1500,0); return 0; }
 switch(m){ case WM_TRAY: if(l==WM_RBUTTONUP||l==WM_LBUTTONUP){ menu(); trim=GetTickCount64()+3000; } return 0;
 case WM_DO: scene_do((int)w); return 0;
 case WM_COMMAND: if(LOWORD(w)>=M_SCENE&&LOWORD(w)<M_SCENE+NSCENE){ go(LOWORD(w)-M_SCENE); return 0; } switch(LOWORD(w)){ case M_LIGHT: scene_do(H_LAMP); once=1; break; case M_PAUSE: paused^=1; break; case M_TIDY: helper(L"--tidy"); break; case M_RESTORE: helper(L"--restore"); break; case M_AUTO: autorun(1); break; case M_AUTOON: autorun(2); break; case M_QUIT: quit=1; } return 0;
 case WM_DISPLAYCHANGE: case WM_DPICHANGED: SetTimer(h,1,1200,0); return 0;
 case WM_SETTINGCHANGE: if(w==SPI_SETWORKAREA)SetTimer(h,1,1200,0); return 0;
 case WM_TIMER: KillTimer(h,1); rebuild(); return 0;
 case WM_POWERBROADCAST: if(w==PBT_POWERSETTINGCHANGE)dispoff=((POWERBROADCAST_SETTING*)l)->Data[0]==0; return TRUE;
 case WM_CLOSE: case WM_ENDSESSION: quit=1; return 0; } return DefWindowProcW(h,m,w,l); }

// is any part of the wallpaper actually on screen?
static int is_desk(HWND w){ if(!w)return 0; w=GetAncestor(w,GA_ROOT); if(w==progman)return 1; wchar_t c[16]; GetClassNameW(w,c,16); return !lstrcmpW(c,L"WorkerW"); }
static int visible(void){ for(int j=0;j<5;j++)for(int i=0;i<8;i++){ POINT p={sw*(2*i+1)/16,sh*(2*j+1)/11}; if(is_desk(WindowFromPoint(p)))return 1; } return 0; }

int WINAPI wWinMain(HINSTANCE h,HINSTANCE a_,LPWSTR cmd,int s_){ (void)a_;(void)s_; hi=h; HWND other=FindWindowW(CLS,0); wchar_t*q=cmd; if(wcsstr(q,L"--tidy")||wcsstr(q,L"--restore")){ CoInitializeEx(0,COINIT_APARTMENTTHREADED); measure(); tidy(wcsstr(q,L"--restore")!=0); return 0; }
 if(other||wcsstr(q,L"--quit")){ if(other){ wchar_t*d=wcsstr(q,L"--do "),*s=wcsstr(q,L"--scene "); if(wcsstr(q,L"--quit"))PostMessageW(other,WM_CLOSE,0,0); else if(s)PostMessageW(other,WM_COMMAND,M_SCENE+_wtoi(s+8),0); else if(wcsstr(q,L"--autostart"))PostMessageW(other,WM_COMMAND,M_AUTOON,0); else if(d)PostMessageW(other,WM_DO,_wtoi(d+5),0); } return 0; }
 PROCESS_POWER_THROTTLING_STATE pt={PROCESS_POWER_THROTTLING_CURRENT_VERSION,PROCESS_POWER_THROTTLING_EXECUTION_SPEED,PROCESS_POWER_THROTTLING_EXECUTION_SPEED}; SetProcessInformation(GetCurrentProcess(),ProcessPowerThrottling,&pt,sizeof pt); // efficiency cores
 { struct { DWORD v,f; } hr={1,0}; HeapSetInformation(0,(HEAP_INFORMATION_CLASS)3/*HeapOptimizeResources*/,&hr,sizeof hr); } SetPriorityClass(GetCurrentProcess(),BELOW_NORMAL_PRIORITY_CLASS);
 WNDCLASSW wc={0}; wc.hInstance=h;wc.lpszClassName=CLS;wc.lpfnWndProc=hproc; RegisterClassW(&wc); wc.lpszClassName=VIEW;wc.lpfnWndProc=vproc; RegisterClassW(&wc); wmTask=RegisterWindowMessageW(L"TaskbarCreated");
 host=CreateWindowExW(WS_EX_TOOLWINDOW,CLS,L"",WS_POPUP,0,0,0,0,0,0,h,0); if(!host)return 1; hpn=RegisterPowerSettingNotification(host,&GUID_CONSOLE_DISPLAY_STATE,DEVICE_NOTIFY_WINDOW_HANDLE);
 struct { BITMAPINFOHEADER b; RGBQUAD c[256]; } bi={{sizeof(BITMAPINFOHEADER),W,-H,1,8}}; HDC sdc=GetDC(0); mdc=CreateCompatibleDC(sdc); dib=CreateDIBSection(sdc,(BITMAPINFO*)&bi,DIB_RGB_COLORS,(void**)&fr,0,0); ReleaseDC(0,sdc); if(!dib)return 1; SelectObject(mdc,dib);
 { DWORD v=0,n=4; if(RegGetValueW(HKEY_CURRENT_USER,KEY,L"Scene",RRF_RT_REG_DWORD,0,&v,&n)==0&&v<NSCENE)cur=(int)v; } ico=mkicon(); tray(NIM_ADD); rebuild(); trim=GetTickCount64()+3000;
 ULONGLONG lt=0,due=0,hid=0,chk=0,pow=0,moved=0; int vis=1,wasd=0,pend=0,on=0,fps=100; DWORD wait=100; POINT om={0}; int btnk=GetSystemMetrics(SM_SWAPBUTTON)?VK_RBUTTON:VK_LBUTTON;
 while(!quit){ MSG m; while(PeekMessageW(&m,0,0,0,PM_REMOVE)){ if(m.message==WM_QUIT)quit=1; TranslateMessage(&m); DispatchMessageW(&m); }
  ULONGLONG now=GetTickCount64(); if(now<due){ DWORD left=(DWORD)(due-now); if(on&&vis){ SHORT k=GetAsyncKeyState(btnk); if(((k&0x8000)&&!wasd)||(k&1)){ pend=1; due=now; continue; } if(left>15)left=15; } // catch quick clicks between slow frames
   MsgWaitForMultipleObjectsEx(0,0,left,QS_ALLINPUT,MWMO_INPUTAVAILABLE); continue; }
  float dt=lt?(now-lt)/1000.f:.03f; lt=now; if(dt>.25f)dt=.25f;
  if(now>=chk){ vis=!paused&&!dispoff&&(FORCEVIS||visible()); chk=now+(vis?300:0); place(); }
  if(now>=pow){ SYSTEM_POWER_STATUS ps; fps=100; if(GetSystemPowerStatus(&ps)){ if(ps.SystemStatusFlag&1)fps=250; else if(ps.ACLineStatus==0)fps=150; } pow=now+10000; }
  if(!vis&&!once){ if(!hid)hid=now; else if(hid>1&&now-hid>8000){ SetProcessWorkingSetSize(GetCurrentProcess(),(SIZE_T)-1,(SIZE_T)-1); hid=1; } // covered for a while: hand the pages back
   wait=dispoff?1500:400; GetAsyncKeyState(btnk); wasd=1; pend=0; on=0; due=now+wait; continue; }
  hid=0; if(!vis)reveal=1; once=0;
  POINT p; GetCursorPos(&p); if(p.x!=om.x||p.y!=om.y){moved=now;om=p;} on=p.x>=0&&p.y>=0&&p.x<sw&&p.y<sh&&is_desk(WindowFromPoint(p)); SHORT k=GetAsyncKeyState(btnk); int down=(k&0x8000)!=0, click=on&&!wasd&&(down||(k&1)||pend); wasd=down; pend=0;
  if(reveal<1)reveal+=dt*1.8f; int live=scene_step(dt,on?p.x/scale:-1,on?p.y/scale+cropy:-1,on,down,click); scene_draw(); u32 pal[256]; int ch=scene_palette(pal); if(ch)SetDIBColorTable(mdc,0,256,(RGBQUAD*)pal); present(ch);
  if(trim&&now>trim){ trim=0; SetProcessWorkingSetSize(GetCurrentProcess(),(SIZE_T)-1,(SIZE_T)-1); } // start-up pages are never used again
  wait=live||reveal<1||(on&&now-moved<700)?33:(DWORD)fps; due=now+wait; }
 UnregisterPowerSettingNotification(hpn); tray(NIM_DELETE); if(view)DestroyWindow(view); return 0; }
