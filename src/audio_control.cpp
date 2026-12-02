#include "audio_control.h"

#include <windows.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <propidl.h>
#include <algorithm>
#include <cwctype>
#include <vector>

namespace audio {
namespace {

// PKEY_Device_FriendlyName, defined here so no extra import library is needed.
const PROPERTYKEY kFriendlyName = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 14 };

template <class T> void Release(T*& p) {
    if (p) { p->Release(); p = nullptr; }
}

struct Com {
    HRESULT hr;
    Com() : hr(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)) {}
    ~Com() { if (SUCCEEDED(hr)) CoUninitialize(); }
};

std::wstring Lower(std::wstring s) {
    for (auto& c : s) c = (wchar_t)towlower(c);
    return s;
}

std::wstring NameOf(IMMDevice* d) {
    std::wstring name;
    IPropertyStore* props = nullptr;
    if (SUCCEEDED(d->OpenPropertyStore(STGM_READ, &props))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(props->GetValue(kFriendlyName, &v)) && v.vt == VT_LPWSTR && v.pwszVal) name = v.pwszVal;
        PropVariantClear(&v);
        Release(props);
    }
    return name;
}

std::wstring IdOf(IMMDevice* d) {
    std::wstring id;
    LPWSTR p = nullptr;
    if (d && SUCCEEDED(d->GetId(&p)) && p) {
        id = p;
        CoTaskMemFree(p);
    }
    return id;
}

// The first active endpoint of `flow` whose name contains `model`; calls `use` with it.
template <class F> bool WithEndpoint(EDataFlow flow, const std::wstring& model, F use) {
    if (model.empty()) return false;
    Com com;
    IMMDeviceEnumerator* en = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                reinterpret_cast<void**>(&en))))
        return false;
    IMMDeviceCollection* list = nullptr;
    bool done = false;
    if (SUCCEEDED(en->EnumAudioEndpoints(flow, DEVICE_STATE_ACTIVE, &list))) {
        IMMDevice* def = nullptr;
        en->GetDefaultAudioEndpoint(flow, eConsole, &def);
        std::wstring defId = IdOf(def);
        Release(def);
        UINT n = 0;
        list->GetCount(&n);
        for (UINT i = 0; i < n && !done; i++) {
            IMMDevice* d = nullptr;
            if (FAILED(list->Item(i, &d))) continue;
            std::wstring name = NameOf(d);
            if (Lower(name).find(Lower(model)) != std::wstring::npos) {
                IAudioEndpointVolume* vol = nullptr;
                if (SUCCEEDED(d->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&vol)))) {
                    use(vol, name, IdOf(d) == defId);
                    Release(vol);
                    done = true;
                }
            }
            Release(d);
        }
        Release(list);
    }
    Release(en);
    return done;
}

Endpoint Read(EDataFlow flow, const std::wstring& model) {
    Endpoint e;
    WithEndpoint(flow, model, [&](IAudioEndpointVolume* vol, const std::wstring& name, bool isDefault) {
        BOOL mute = FALSE;
        float level = 0;
        vol->GetMute(&mute);
        vol->GetMasterVolumeLevelScalar(&level);
        e.found = true;
        e.muted = mute != FALSE;
        e.volume = level;
        e.isDefault = isDefault;
        e.name = name;
    });
    return e;
}

}  // namespace

Headset Find(const std::wstring& model) {
    Headset h;
    h.speakers = Read(eRender, model);
    h.microphone = Read(eCapture, model);
    return h;
}

// "Razer BlackShark V3" -> "V3": the last word with a digit, else the last word.
std::wstring ModelToken(const std::wstring& deviceName) {
    std::vector<std::wstring> words;
    std::wstring w;
    for (wchar_t c : deviceName + L" ") {
        if (c == L' ') {
            if (!w.empty()) words.push_back(w);
            w.clear();
        } else {
            w += c;
        }
    }
    for (size_t i = words.size(); i-- > 0;)
        for (wchar_t c : words[i])
            if (iswdigit(c)) return words[i];
    return words.empty() ? L"" : words.back();
}

bool SetMuted(const std::wstring& model, bool microphone, bool muted) {
    bool ok = false;
    WithEndpoint(microphone ? eCapture : eRender, model, [&](IAudioEndpointVolume* vol, const std::wstring&, bool) {
        ok = SUCCEEDED(vol->SetMute(muted ? TRUE : FALSE, nullptr));
    });
    return ok;
}

bool SetVolume(const std::wstring& model, bool microphone, float volume) {
    bool ok = false;
    WithEndpoint(microphone ? eCapture : eRender, model, [&](IAudioEndpointVolume* vol, const std::wstring&, bool) {
        ok = SUCCEEDED(vol->SetMasterVolumeLevelScalar(std::clamp(volume, 0.f, 1.f), nullptr));
    });
    return ok;
}

}  // namespace audio
