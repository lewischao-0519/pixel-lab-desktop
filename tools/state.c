// read-only: is our menu still open, is the host window responding?
#include <windows.h>
#include <stdio.h>
int main(void){ HWND h=FindWindowW(L"PlasmaLabHost",0); DWORD a=0,b,t=GetWindowThreadProcessId(h,&a); int n=0; for(HWND k=0;(k=FindWindowExW(0,k,L"#32768",0))!=0;){ GetWindowThreadProcessId(k,&b); if(a==b&&IsWindowVisible(k))n++; } GUITHREADINFO g={sizeof g}; GetGUIThreadInfo(t,&g); DWORD_PTR r; LRESULT ok=SendMessageTimeoutW(h,WM_NULL,0,0,SMTO_ABORTIFHUNG,1000,&r); printf("host %p pid %lu  open menus %d  inmenu %d  responds %d\n",(void*)h,a,n,!!(g.flags&GUI_INMENUMODE),(int)ok); }
