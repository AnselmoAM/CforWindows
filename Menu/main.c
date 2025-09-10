#include <windows.h>
#include <commctrl.h>
#include "menu.h"

#define NUMBUTTONS 12

LRESULT CALLBACK ProcJan(HWND, UINT, WPARAM, LPARAM);
void InitToolbar(void);

HBRUSH Brush[6];
TBBUTTON tbButton [NUMBUTTONS];
HWND tbwnd;
int ToolBarActive;
UINT		wSelection;
HMENU		hMenu;

char szNomeAplic[] = "Menu";

int WINAPI WinMain(HINSTANCE hCopia,
                     HINSTANCE hCopiaAnt,
                     LPSTR     szLinhaCmd,
                     int       iCmdMostrar)
{
 	/* TODO: Place code here.*/
	HWND		hjan;
	MSG			msg;
	WNDCLASS	classejan;
	HACCEL		hAccel;
	int			I;
	
	classejan.style			=CS_HREDRAW | CS_VREDRAW;
	classejan.lpfnWndProc	=ProcJan;
	classejan.cbClsExtra	=0;
	classejan.cbWndExtra	=0;
	classejan.hInstance		=hCopia;
	classejan.hIcon			=LoadIcon(NULL,IDI_APPLICATION);
	classejan.hCursor		=LoadCursor(NULL, IDC_ARROW);
	classejan.hbrBackground	=GetStockObject(WHITE_BRUSH);
	classejan.lpszMenuName	=szNomeAplic;
	classejan.lpszClassName	=szNomeAplic;
	
	if(!RegisterClass (&classejan)) returm 0;
	
	hjan = CreateWindow(szNomeAplic, "Programa com Menu",
						WS_OVERLAPPEDWINDOW, CW_USEDEFAULT,
						CW_USEDEFAULT, CW_USEDEFAULT,
						CW_USEDEFAULT, HWND_DESKTOP, NULL,
						hCopia, NULL);
						
	hAccel = LoadAccelerators(hCopia, szNomeAplic);
	
	InitToolbar();
	InitCommonControls();
	
	tbwnd = CreateToolbarEx (hjan, WS_VISIBLE | WS_CHILD | WS_BORDER |
							TBSTYLE_TOOLTIPS, IDM_TOOLBAR,
							NUMBUTTONS, hCopia, IDTB_BMP, tbButtons,
							NUMBUTTONS, 0, 0, 16, 16, sizeof(TBBUTTON));
							
	ShowWindow(hjan, iCmdMostrar);
	UpdateWindow(hjan);
	
	while(GetMessage(&msg, NULL, 0, 0)){
		if(!TranslateAccelerator(hjan, hAccel, &msg)){
			
		}
	}
	
	return 0;
}
