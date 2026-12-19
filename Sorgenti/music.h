/* FR2 PC 2004. Keep music on the DirectShow graph owned by the game. */
#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dshow.h>
#include <stdio.h>
#include <wchar.h>
static const GUID legacy={0x6b6d0800,0x9ada,0x11d0,{0xa5,0x20,0,0xa0,0xd1,1,0x29,0xc0}};
static const GUID reader={0x187463a0,0x5bb7,0x11d3,{0xac,0xbe,0,0x80,0xc7,0x5e,0x24,0x6e}};
static HRESULT createSource(const GUID *id,IBaseFilter **src){
 *src=NULL;
 return CoCreateInstance(id,NULL,CLSCTX_INPROC_SERVER,&IID_IBaseFilter,(void**)src);
}
// FR2 removes the previous source but leaves the decoder and renderer.
// WM ASF Reader can accumulate stale filters on subsequent Render calls.
// Rebuild only the dedicated WMA graph, retaining the game's graph object.
static HRESULT resetMusicGraph(IGraphBuilder *graph){
 IEnumFilters *it=NULL;
 HRESULT hr=IGraphBuilder_EnumFilters(graph,&it);
 if(FAILED(hr))return hr;
 for(;;){
  IBaseFilter *filter=NULL;
  hr=IEnumFilters_Next(it,1,&filter,NULL);
  if(hr!=S_OK)break;
  hr=IGraphBuilder_RemoveFilter(graph,filter);
  IBaseFilter_Release(filter);
  if(FAILED(hr))break;
  hr=IEnumFilters_Reset(it);
  if(FAILED(hr))break;
 }
 IEnumFilters_Release(it);
 return hr==S_FALSE?S_OK:hr;
}
// The caller takes the initial reference, just as in FR2. The graph owns
// its separate reference until FR2 removes the source at the next track.
static HRESULT openTrack(IGraphBuilder *graph,const WCHAR *file,IBaseFilter **result){
 if(!graph||!file||!result)return E_POINTER;
 *result=NULL;
 IBaseFilter *src=NULL;
 IFileSourceFilter *files=NULL;
 IEnumPins *pins=NULL;
 HRESULT hr=createSource(&reader,&src);
 if(FAILED(hr))return hr;
 hr=resetMusicGraph(graph);
 if(FAILED(hr)){IBaseFilter_Release(src);return hr;}
 BOOL added=FALSE;
 hr=IBaseFilter_QueryInterface(src,&IID_IFileSourceFilter,(void**)&files);
 if(FAILED(hr))goto done;
 hr=IGraphBuilder_AddFilter(graph,src,L"WMA Source Filter");
 if(FAILED(hr))goto done;
 added=TRUE;
 hr=IFileSourceFilter_Load(files,file,NULL);
 if(FAILED(hr))goto done;
 hr=IBaseFilter_EnumPins(src,&pins);
 if(FAILED(hr))goto done;
 hr=VFW_E_NOT_FOUND;
 IPin *pin=NULL;
 while(IEnumPins_Next(pins,1,&pin,NULL)==S_OK){
  PIN_DIRECTION dir;
  if(SUCCEEDED(IPin_QueryDirection(pin,&dir))&&dir==PINDIR_OUTPUT){
   hr=IGraphBuilder_Render(graph,pin);
   if(SUCCEEDED(hr)){
    // Reset the graph clock retained across tracks, when supported.
    IMediaSeeking *seek=NULL;
    if(SUCCEEDED(IGraphBuilder_QueryInterface(graph,&IID_IMediaSeeking,(void**)&seek))){
     LONGLONG zero=0;
     IMediaSeeking_SetPositions(seek,&zero,AM_SEEKING_AbsolutePositioning,NULL,AM_SEEKING_NoPositioning);
     IMediaSeeking_Release(seek);
    }
   }
   IPin_Release(pin);
   break;
  }
  IPin_Release(pin);
 }
done:
 if(pins)IEnumPins_Release(pins);
 if(files)IFileSourceFilter_Release(files);
 if(FAILED(hr)){
  if(added)IGraphBuilder_RemoveFilter(graph,src);
  IBaseFilter_Release(src);
 }else *result=src;
 return hr;
}
