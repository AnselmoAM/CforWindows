#include <windows.h>

//protótipo da função = ProcJan
LRESULT CALLBACK ProcJan(HWND, UINT, WPARAM, LPARAM);
char szNomeAplic[]="Principal";

//função WinMain faz a entrada no porgrama
int WINAPI WinMain(HINSTANCE hCopia,
                     HINSTANCE hCopiaAnt,
                     LPSTR     szLinhaCmd,
                     int       iCmdMostrar)
{
 	/* TODO: Place code here.*/
 	//características adicionais da janela
	HWND		hjan;
	MSG			msg;
	WNDCLASS	classejan;
	
	classejan.style			=CS_HREDRAW | CS_VREDRAW;
	classejan.lpfnWndProc	=ProcJan;
	classejan.cbClsExtra	=0;
	classejan.cbWndExtra	=0;
	classejan.hInstance		=hCopia;
	classejan.hIcon			=LoadIcon(NULL, IDI_APPLICATION);
	classejan.hCursor		=LoadCursor(NULL, IDC_ARROW);
	classejan.hbrBackground	=GetStockObject(WHITE_BRUSH);
	classejan.lpszMenuName	=NULL;
	classejan.lpszClassName	=szNomeAplic;
	
	//registro da classe da janela para ela poder ser criada
	if(!RegisterClass(&classejan)) return 0;
	
	
	//função que cria a janela
	hjan = CreateWindow(szNomeAplic, "Janela Principal",
						WS_OVERLAPPEDWINDOW, CW_USEDEFAULT,
						CW_USEDEFAULT, CW_USEDEFAULT,
						CW_USEDEFAULT, HWND_DESKTOP, NULL, hCopia,
						NULL);

//funções responsáveis por exibir a janela						
ShowWindow(hjan, iCmdMostrar);
UpdateWindow(hjan);

//responsável pela ativação do procedimento de janela para que o programa possa receber 
//entradas do usuário
while(GetMessage(&msg, NULL, 0, 0)){

	TranslateMessage(&msg);
	DispatchMessage(&msg);
	}
	return msg.wParam;
}						
//definição do procedimento de janela
LRESULT CALLBACK ProcJan(HWND hjan, UINT iMsg, WPARAM wParam,
				LPARAM lParam){
		
//determina a mensagem para que o procedimento de janela possa procesá-la
		switch(iMsg){		
			case WM_DESTROY:
				PostQuitMessage(0);
				return 0;
		}
//responsável por receber todas as mensagens que o procedimento de janela não porcessar					
	return DefWindowProc(hjan, iMsg, wParam, lParam);			
}
