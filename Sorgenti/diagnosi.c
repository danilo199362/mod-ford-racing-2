#include "music.h"
static HRESULT probe(const GUID *id){
 IBaseFilter *source;
 HRESULT hr=createSource(id,&source);
 if(SUCCEEDED(hr))IBaseFilter_Release(source);
 return hr;
}
static int tracks(int argc,wchar_t **argv){
 IGraphBuilder *graph=NULL;
 HRESULT hr=CoCreateInstance(&CLSID_FilterGraph,NULL,CLSCTX_INPROC_SERVER,&IID_IGraphBuilder,(void**)&graph);
 if(FAILED(hr))return 2;
 int failed=0;
 for(int k=2;k<argc;k++){
  IBaseFilter *source=NULL;
  hr=openTrack(graph,argv[k],&source);
  wprintf(L"%08lX  %ls\n",(DWORD)hr,argv[k]);
  if(FAILED(hr)){failed++;continue;}
  if(FAILED(IGraphBuilder_RemoveFilter(graph,source)))failed++;
  IBaseFilter_Release(source);
 }
 IGraphBuilder_Release(graph);
 return failed;
}
int wmain(int argc,wchar_t **argv){
 HRESULT hr=CoInitialize(NULL);
 if(FAILED(hr))return 2;
 HRESULT orig=probe(&legacy),alt=probe(&reader);
 int ret=0;
 if(argc>2&&!wcscmp(argv[1],L"--test"))ret=tracks(argc,argv);
 else{
  wchar_t text[750];
  swprintf(text,750,L"Filtro originale (32 bit)    0x%08lX\nWM ASF Reader (32 bit)    0x%08lX\n\n%ls\n\nVerifica locale. Nessuna modifica al sistema.",
   (DWORD)orig,(DWORD)alt,SUCCEEDED(orig)?
   L"Il filtro originale risponde. Se FR2 mostra WMA:347, verifica usando lo stesso account del gioco.":
   SUCCEEDED(alt)?L"Il filtro originale non risponde. Prova il modulo FR2WMA.asi per usare il lettore alternativo.":
   L"Entrambi i filtri non rispondono. Verifica le funzioni multimediali di Windows. Su Windows N installa Media Feature Pack e riavvia.");
  if(argc>1)wprintf(L"%ls\n",text);
  else MessageBoxW(NULL,text,L"Ford Racing 2 - Diagnosi WMA:347",MB_OK|MB_ICONINFORMATION);
 }
 CoUninitialize();
 return ret;
}
