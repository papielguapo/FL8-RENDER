#define NOMINMAX
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <string>
#include <cstring>
struct Effect;
using Dispatch=intptr_t(__cdecl*)(Effect*,int,int,intptr_t,void*,float);
struct Effect{int32_t magic;Dispatch dispatch;void*process;void*set;void*get;int32_t programs,params,inputs,outputs,flags;intptr_t r1,r2;int32_t delay,quality,quality2;float ratio;void*object,*user;int32_t id,version;void(__cdecl*replace)(Effect*,float**,float**,int32_t);void*dreplace;char future[56];};
struct TimeInfo {double samplePos=0,sampleRate=48000,nano=0,ppq=0,tempo=120,bar=0,cycleStart=0,cycleEnd=0;int num=4,den=4,smpteOff=0,smpteRate=0,nextClock=0,flags=512|1024|2048|8192;};static TimeInfo ti;
static LRESULT CALLBACK panelProc(HWND w,UINT m,WPARAM a,LPARAM b){if(m==WM_CLOSE){ShowWindow(w,SW_HIDE);return 0;}return DefWindowProcW(w,m,a,b);}
static void pump(){MSG m;while(PeekMessage(&m,nullptr,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessage(&m);}}
static intptr_t __cdecl host(Effect*,int op,int,intptr_t,void*ptr,float){switch(op){case 1:return 2400;case 3:pump();return 0;case 7:return (intptr_t)&ti;case 16:return intptr_t(ti.sampleRate);case 17:return 512;case 23:return 4;case 32:if(ptr)strcpy_s((char*)ptr,64,"papielguapo");return 1;case 33:if(ptr)strcpy_s((char*)ptr,64,"FL8 Render Bridge");return 1;case 34:return 1000;case 37:return 1;default:return 0;}}
// FL8's own VSTi serializes a 560-byte wrapper prefix before the FLP stream.
// This prefix contains only a single program name and unmapped parameter slots.
static std::vector<char>wrap(const std::vector<char>&project){std::vector<char>b(560,0);uint32_t magic=0x7ffffffc,one=1;memcpy(b.data(),&magic,4);memcpy(b.data()+4,&one,4);memcpy(b.data()+12,&one,4);memcpy(b.data()+16,"Default",7);memset(b.data()+48,255,504);b.insert(b.end(),project.begin(),project.end());return b;}
struct RegistrySandbox{
 HKEY real=nullptr,root=nullptr;std::wstring path;bool enabled=false;
 bool copy(const wchar_t*source){HKEY a=nullptr,b=nullptr;LSTATUS first=RegOpenKeyExW(real,source,0,KEY_READ,&a);if(first!=ERROR_SUCCESS){printf("Registry open %ld\n",first);return false;}auto create=RegCreateKeyExW(root,source,0,nullptr,REG_OPTION_NON_VOLATILE,KEY_ALL_ACCESS,nullptr,&b,nullptr);auto cp=create==ERROR_SUCCESS?RegCopyTreeW(a,nullptr,b):create;printf("Registry copy %ld\n",cp);if(b)RegCloseKey(b);RegCloseKey(a);return cp==ERROR_SUCCESS;}
 void set(const wchar_t*key,const wchar_t*name,const std::wstring&value){HKEY h=nullptr;if(RegCreateKeyExW(root,key,0,nullptr,REG_OPTION_NON_VOLATILE,KEY_ALL_ACCESS,nullptr,&h,nullptr)==ERROR_SUCCESS){RegSetValueExW(h,name,0,REG_SZ,(const BYTE*)value.c_str(),DWORD((value.size()+1)*2));RegCloseKey(h);}}
 bool start(const std::wstring&install,int quality,const std::wstring&job,bool clean){auto openResult=RegOpenCurrentUser(KEY_ALL_ACCESS,&real);printf("Open current user: %ld\n",openResult);path=L"Software\\FL8RenderBridgeEnginePrivate-"+job;if(!real)return false;auto rootResult=RegCreateKeyExW(real,path.c_str(),0,nullptr,REG_OPTION_NON_VOLATILE,KEY_ALL_ACCESS,nullptr,&root,nullptr);printf("Create private key: %ld\n",rootResult);if(rootResult!=ERROR_SUCCESS)return false;
  if(!clean)copy(L"Software\\Image-Line");else printf("Fresh profile: no installed Image-Line configuration copied.\n");
  copy(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\User Shell Folders");copy(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Folders");
  const wchar_t*shared=L"Software\\Image-Line\\Shared\\Paths";set(shared,L"FL Studio engine",install+L"\\FLEngine.dll");set(shared,L"FL Studio",install+L"\\FL.exe");set(shared,L"Install path",install);
  const wchar_t*general=L"Software\\Image-Line\\FL Studio 8\\General";set(general,L"Template",install+L"\\Data\\Projects\\Templates\\Minimal\\Basic with limiter\\Basic with limiter.flp");
  set(L"Software\\Image-Line\\FL Studio 8\\General\\MIDIForm",L"IPBox",std::to_wstring(quality));set(L"Software\\Image-Line\\FL Studio 8\\General\\WAVRenderForm",L"IPBox",std::to_wstring(quality));
  enabled=RegOverridePredefKey(HKEY_CURRENT_USER,root)==ERROR_SUCCESS;return enabled;
 }
 ~RegistrySandbox(){if(enabled)RegOverridePredefKey(HKEY_CURRENT_USER,nullptr);if(root)RegCloseKey(root);if(real){if(!path.empty())RegDeleteTreeW(real,path.c_str());RegCloseKey(real);}}
};
int wmain(int argc,wchar_t**argv){
 if(argc!=8&&argc!=9){fprintf(stderr,"Usage: engine FL8-folder project.flp output.f32 frames rate quality show\n");return 2;}setvbuf(stdout,nullptr,_IONBF,0);SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);OleInitialize(nullptr);
 std::wstring install=argv[1];int frames=_wtoi(argv[4]),rate=_wtoi(argv[5]),quality=_wtoi(argv[6]);bool show=_wtoi(argv[7])!=0;if(frames<1||frames>192000*601||rate<22050||rate>192000||quality<0||quality>5)return 3;ti.sampleRate=rate;
 HANDLE mutex=CreateMutexW(nullptr,FALSE,L"Local\\PAPIELGUAPO-FL8-RenderBridge");if(!mutex||WaitForSingleObject(mutex,0)!=WAIT_OBJECT_0){fprintf(stderr,"Another FL8 bridge render is running.\n");return 4;}
 RegistrySandbox registry;if(!registry.start(install,quality,std::filesystem::path(argv[2]).parent_path().filename().wstring(),argc==9&&std::wstring(argv[8])==L"clean-profile")){fprintf(stderr,"Cannot isolate FL8 registry configuration.\n");return 5;}
 SetCurrentDirectoryW(install.c_str());SetDllDirectoryW(install.c_str());std::ifstream input(std::filesystem::path(argv[2]),std::ios::binary);std::vector<char>project((std::istreambuf_iterator<char>(input)),{});if(project.size()<22||memcmp(project.data(),"FLhd",4))return 6;
 auto lib=LoadLibraryW((install+L"\\System\\Plugin\\VSTi\\FL Studio VSTi.dll").c_str());if(!lib){fprintf(stderr,"Cannot load installed FL8 VSTi: %lu\n",GetLastError());return 7;}auto entry=(Effect*(__cdecl*)(void*))GetProcAddress(lib,"VSTPluginMain");if(!entry)entry=(Effect*(__cdecl*)(void*))GetProcAddress(lib,"main");if(!entry)return 8;auto e=entry((void*)host);if(!e||e->magic!=0x56737450)return 9;
 e->dispatch(e,0,0,0,nullptr,0);e->dispatch(e,10,0,0,nullptr,float(rate));e->dispatch(e,11,0,512,nullptr,0);WNDCLASSW wc{};wc.hInstance=GetModuleHandle(nullptr);wc.lpfnWndProc=panelProc;wc.lpszClassName=L"FL8RenderBridgePanel";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=CreateSolidBrush(RGB(44,55,60));RegisterClassW(&wc);DWORD style=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;auto window=CreateWindowExW(0,wc.lpszClassName,L"FL8 Render Bridge Engine",style,100,100,160,120,nullptr,nullptr,wc.hInstance,nullptr);e->dispatch(e,14,0,0,window,0);
 for(int i=0;i<100;i++){pump();Sleep(20);}struct EditorRect{short top,left,bottom,right;};EditorRect*panel=nullptr;e->dispatch(e,13,0,0,&panel,0);int width=128,height=96;if(panel){int w=panel->right-panel->left,h=panel->bottom-panel->top;if(w>0&&w<2000&&h>0&&h<2000){width=w;height=h;}}RECT bounds{0,0,width,height};AdjustWindowRectEx(&bounds,style,FALSE,0);SetWindowPos(window,nullptr,0,0,bounds.right-bounds.left,bounds.bottom-bounds.top,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);printf("Motor panel client: %d x %d pixels\n",width,height);if(show)ShowWindow(window,SW_SHOWNOACTIVATE);auto state=wrap(project);e->dispatch(e,24,0,intptr_t(state.size()),state.data(),0);for(int i=0;i<250;i++){pump();Sleep(20);}
 // Do not call effGetChunk here: FL8 treats it as saving a project and
 // may remove trial plugins. Verify the expected native modules read-only.
 auto contains=[&](const char*name){return std::search(project.begin(),project.end(),name,name+strlen(name))!=project.end();};
 for(auto pair:{std::pair<const char*,const wchar_t*>{"Maximus",L"Maximus.dll"},{"Fruity Limiter",L"Fruity Limiter.dll"},{"Fruity soft clipper",L"Fruity Soft Clipper.dll"}}){if(contains(pair.first)&&!GetModuleHandleW(pair.second)){fprintf(stderr,"Expected original plugin did not load: %s\n",pair.first);return 10;}}
 auto bytes=state.size();
 auto engine=GetModuleHandleW(L"FLEngine.dll");wchar_t actual[MAX_PATH]{};if(!engine||!GetModuleFileNameW(engine,actual,MAX_PATH)||_wcsicmp(actual,(install+L"\\FLEngine.dll").c_str())){fprintf(stderr,"Unexpected engine path; refusing render.\n");return 11;}for(auto name:{L"Fruity Limiter.dll",L"Fruity Soft Clipper.dll",L"Maximus.dll"}){if(auto module=GetModuleHandleW(name)){wchar_t file[32768]{};GetModuleFileNameW(module,file,32768);auto expected=install+L"\\Plugins\\Fruity\\Effects\\";if(_wcsnicmp(file,expected.c_str(),expected.size())){fprintf(stderr,"Effect loaded outside the selected runtime.\n");return 14;}wprintf(L"Runtime effect: %s\n",file);}}
 printf("Verified FL8 FLEngine.dll; %d Hz; interpolation %d; project bytes %lld\n",rate,quality,(long long)bytes);
 if(e->outputs<2||!e->replace)return 12;e->dispatch(e,12,0,1,nullptr,0);e->dispatch(e,71,0,0,nullptr,0);
 struct Midi{int type=1,bytes=32,delta=0,flags=0,len=0,off=0;unsigned char data[4]={0x90,60,127,0};char detune=0,offvel=0,r1=0,r2=0;};Midi note;struct Events{int n=1;intptr_t reserved=0;void*events[2];};Events events;events.events[0]=&note;events.events[1]=nullptr;e->dispatch(e,25,0,0,&events,0);
 std::vector<std::vector<float>>channels(size_t(e->outputs),std::vector<float>(512));std::vector<float*>pointers;for(auto&c:channels)pointers.push_back(c.data());std::ofstream out(std::filesystem::path(argv[3]),std::ios::binary);if(!out)return 13;
 for(int offset=0;offset<frames;offset+=512){int count=std::min(512,frames-offset);ti.samplePos=offset;ti.ppq=offset/double(rate)*2;ti.flags=(offset?0:1)|512|1024|2048|8192;for(auto&c:channels)std::fill(c.begin(),c.end(),0.f);e->replace(e,nullptr,pointers.data(),count);for(int i=0;i<count;i++){float lr[2]={channels[0][i],channels[1][i]};out.write((char*)lr,8);}pump();}out.flush();bool ok=bool(out);out.close();e->dispatch(e,72,0,0,nullptr,0);e->dispatch(e,12,0,0,nullptr,0);e->dispatch(e,15,0,0,nullptr,0);e->dispatch(e,1,0,0,nullptr,0);DestroyWindow(window);ReleaseMutex(mutex);CloseHandle(mutex);printf("Completed %d frames.\n",frames);return ok?0:14;
}
