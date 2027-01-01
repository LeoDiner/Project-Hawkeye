#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include "natives.h"
#include "polish_curve.h"
#include <windows.h>
#include <cmath>
#include <cstdint>
namespace {
struct Context { uint64_t* args; uint64_t* ret; int32_t argc; int32_t retc; };
using Handler=void(__fastcall*)(Context*);
constexpr uintptr_t configRva=0x044c3b40, zoomRva=0x044c3b90, managerRva=0x074fc260;
constexpr uint32_t stamp=1794606036u;
template<class T> bool read(uintptr_t address,T& out) {return memRead(reinterpret_cast<const void*>(address),&out,sizeof(out))!=FALSE;}
bool executable(uintptr_t base,const IMAGE_NT_HEADERS64& nt,uintptr_t rva,uintptr_t offset) {
    for(unsigned i=0;i<nt.FileHeader.NumberOfSections;++i){
        IMAGE_SECTION_HEADER s{};
        if(!read(base+offset+i*sizeof(s),s))return false;
        const auto span=(std::max)(s.Misc.VirtualSize,s.SizeOfRawData);
        if((s.Characteristics&IMAGE_SCN_MEM_EXECUTE)&&rva>=s.VirtualAddress&&rva-s.VirtualAddress<span)return true;
    }return false;
}
bool validate(uintptr_t base,size_t size) {
    IMAGE_DOS_HEADER dos{}; IMAGE_NT_HEADERS64 nt{};
    if(!base||size<0x0B06D000u||!read(base,dos)||dos.e_magic!=IMAGE_DOS_SIGNATURE||dos.e_lfanew<64)return false;
    const auto off=static_cast<size_t>(dos.e_lfanew);
    if(off>size||sizeof(nt)>size-off||!read(base+off,nt))return false;
    if(nt.Signature!=IMAGE_NT_SIGNATURE||nt.FileHeader.Machine!=IMAGE_FILE_MACHINE_AMD64||nt.FileHeader.TimeDateStamp!=stamp||nt.OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR64_MAGIC||nt.OptionalHeader.SizeOfImage>size||nt.OptionalHeader.SizeOfImage<0x0B06D000u||nt.FileHeader.SizeOfOptionalHeader<sizeof(IMAGE_OPTIONAL_HEADER64))return false;
    const auto sections=off+offsetof(IMAGE_NT_HEADERS64,OptionalHeader)+nt.FileHeader.SizeOfOptionalHeader;
    if(sections>size||nt.FileHeader.NumberOfSections==0||nt.FileHeader.NumberOfSections>(size-sections)/sizeof(IMAGE_SECTION_HEADER))return false;
    return executable(base,nt,configRva,sections)&&executable(base,nt,zoomRva,sections);
}
uintptr_t scaleAddress(uintptr_t base) {
    uintptr_t manager=0, table=0; uint16_t count=0;
    if(!read(base+managerRva,manager)||manager<0x10000u||manager%8||!read(manager+0x60,table)||table<0x10000u||!read(manager+0x68,count)||count<3||count>64)return 0;
    struct Profile{uint32_t key;float scale;}; bool c=false,k=false,t=false;
    for(unsigned i=0;i<count;++i){Profile p{};if(!read(table+i*sizeof(p),p)||!std::isfinite(p.scale))return 0;
        if(p.key==0x3589012a&&std::abs(p.scale-.60f)<.0005f)c=true;
        if(p.key==0x111bf7a4&&std::abs(p.scale-.30f)<.0005f)k=true;
        if(p.key==0x2beceb22&&std::abs(p.scale-.01f)<.0005f)t=true;
    }return c&&k&&t?manager+0x4a0:0;
}
bool setProfile(uintptr_t base,uintptr_t rva,uint32_t hash) {
    uint64_t args[]={static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(hash)))},ret[4]{};
    Context ctx{args,ret,1,4};
    __try {reinterpret_cast<Handler>(base+rva)(&ctx);return true;}
    __except(GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION||GetExceptionCode()==EXCEPTION_IN_PAGE_ERROR?EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH){return false;}
}
void mainScript(){
    size_t size=0;uintptr_t base=0;
    for(unsigned i=0;i<1200&&!base;++i){auto p=reinterpret_cast<uintptr_t>(getGameImage(&size));if(validate(p,size))base=p;else WAIT(100);}
    if(!base||!nativeExists(0x6471F11FF69D8A77ull)||!nativeExists(0xD1F0E9882BD42914ull)||!nativeExists(0xE5D157829F6B52FEull)||!nativeExists(0x5ACC207E04945AEFull)){OutputDebugStringA("Hawkeye VISE RC1: unsupported image or natives; inactive.");for(;;)WAIT(1000);}
    bool country=false; ULONGLONG last=0;
    for(;;){
        WAIT(0);const auto now=GetTickCount64();if(now-last<16)continue;
        const float dt=(std::min)(.1f,static_cast<float>(now-last)/1000.f);last=now;
        const auto ped=PLAYER::PLAYER_PED_ID();if(!ped.valid()||!ENTITY::DOES_ENTITY_EXIST(ped))continue;
        const auto car=PED::GET_VEHICLE_PED_IS_USING(ped,FALSE);
        float mph=0;if(car.valid()){if(!ENTITY::DOES_ENTITY_EXIST(car))continue;mph=ENTITY::GET_ENTITY_SPEED(car)*2.2369363f;if(!std::isfinite(mph)||mph<0)continue;}
        auto addr=scaleAddress(base);float prior=0;
        if(!addr||!read(addr,prior)||!std::isfinite(prior)||prior<.0099f||prior>1.051f)continue;
        const bool nextCountry=polish::useCountry(mph,country);
        if(nextCountry!=country){
            if(!setProfile(base,configRva,nextCountry?0xe85aa1b0:0xeec15169)||!setProfile(base,zoomRva,nextCountry?0x111bf7a4:0x3589012a)){OutputDebugStringA("Hawkeye VISE RC1: radar call failed; inactive.");for(;;)WAIT(1000);}
            country=nextCountry;addr=scaleAddress(base);if(!addr)continue;
        }
        const float target=polish::zoom(mph);
        float next=target+(prior-target)*std::exp(-polish::response(mph)*dt);
        if(std::abs(next-target)<.0005f)next=target;
        float actual=0;if(read(addr,actual)&&actual!=next&&!memWrite(reinterpret_cast<void*>(addr),&next,sizeof(next))){OutputDebugStringA("Hawkeye VISE RC1: write refused; inactive.");for(;;)WAIT(1000);}
    }
}
}
BOOL APIENTRY DllMain(HMODULE module,DWORD reason,LPVOID){
    if(reason==DLL_PROCESS_ATTACH)scriptRegister(module,mainScript);
    else if(reason==DLL_PROCESS_DETACH)scriptUnregister(module);
    return TRUE;
}
