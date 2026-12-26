#define COBJMACROS
#define INITGUID
#include <windows.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <exdisp.h>
#include <servprov.h>
#include <stdio.h>
static const GUID TLB={0x4C96BE40,0x915C,0x11CF,{0x99,0xD3,0x00,0xAA,0x00,0x4A,0xE8,0x37}};
static void dump(HWND h,int d){wchar_t c[64];RECT r;GetClassNameW(h,c,64);GetWindowRect(h,&r);
 printf("%*s%p %ls vis=%d ex=%08lx st=%08lx [%ld %ld %ld %ld]\n",d*2,"",h,c,IsWindowVisible(h),GetWindowLongW(h,GWL_EXSTYLE),GetWindowLongW(h,GWL_STYLE),r.left,r.top,r.right,r.bottom);
 for(HWND k=GetWindow(h,GW_CHILD);k;k=GetWindow(k,GW_HWNDNEXT))dump(k,d+1);}
static BOOL CALLBACK ew(HWND h,LPARAM l){wchar_t c[64];GetClassNameW(h,c,64);if(!wcscmp(c,L"WorkerW")||!wcscmp(c,L"Progman"))dump(h,0);return 1;}
static BOOL CALLBACK em(HMONITOR m,HDC d,LPRECT r,LPARAM l){MONITORINFO i={sizeof i};GetMonitorInfoW(m,&i);printf("MON %ld %ld %ld %ld work %ld %ld %ld %ld\n",r->left,r->top,r->right,r->bottom,i.rcWork.left,i.rcWork.top,i.rcWork.right,i.rcWork.bottom);return 1;}
int main(){SetConsoleOutputCP(65001);SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);CoInitialize(0);
 EnumDisplayMonitors(0,0,em,0);EnumWindows(ew,0);
 IShellWindows*sw=0;CoCreateInstance(&CLSID_ShellWindows,0,CLSCTX_ALL,&IID_IShellWindows,(void**)&sw);
 VARIANT a={0},b={0};long hw;IDispatch*dp=0;a.vt=VT_I4;a.lVal=CSIDL_DESKTOP;
 HRESULT hr=IShellWindows_FindWindowSW(sw,&a,&b,SWC_DESKTOP,&hw,SWFO_NEEDDISPATCH,&dp);printf("find %lx\n",hr);if(!dp)return 1;
 IServiceProvider*sp=0;IDispatch_QueryInterface(dp,&IID_IServiceProvider,(void**)&sp);IShellBrowser*br=0;IServiceProvider_QueryService(sp,&TLB,&IID_IShellBrowser,(void**)&br);
 IShellView*sv=0;IShellBrowser_QueryActiveShellView(br,&sv);IFolderView2*fv=0;IShellView_QueryInterface(sv,&IID_IFolderView2,(void**)&fv);
 int n=0;IFolderView2_ItemCount(fv,SVGIO_ALLVIEW,&n);POINT s;IFolderView2_GetSpacing(fv,&s);FOLDERVIEWMODE vm;int isz;IFolderView2_GetViewModeAndIconSize(fv,&vm,&isz);DWORD fl;IFolderView2_GetCurrentFolderFlags(fv,&fl);printf("n=%d spacing %ld %ld icon %d flags %lx\n",n,s.x,s.y,isz,fl);
 IShellFolder*sf=0;IFolderView2_GetFolder(fv,&IID_IShellFolder,(void**)&sf);
 for(int i=0;i<n;i++){LPITEMIDLIST p;POINT q;STRRET r;wchar_t w[260];IFolderView2_Item(fv,i,&p);IFolderView2_GetItemPosition(fv,p,&q);IShellFolder_GetDisplayNameOf(sf,p,0,&r);StrRetToBufW(&r,p,w,260);SFGAOF at=SFGAO_FOLDER|SFGAO_LINK|SFGAO_STREAM;LPCITEMIDLIST cp=p;IShellFolder_GetAttributesOf(sf,1,&cp,&at);char u[600];WideCharToMultiByte(65001,0,w,-1,u,600,0,0);printf("%4ld %4ld %s %s\n",q.x,q.y,(at&SFGAO_FOLDER)&&!(at&SFGAO_STREAM)?"DIR":"   ",u);CoTaskMemFree(p);}
}
