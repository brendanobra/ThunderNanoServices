#pragma once

#include "Module.h"

extern "C" {
void rust_hello(char* buf, size_t len);
void rust_wasm_add(char* buf, size_t len);
uint32_t WasmAddArgs(const Core::JSON::DecUInt32& a,
    const Core::JSON::DecUInt32& b,
    Core::JSON::String& response);
}

namespace WPEFramework {
namespace Plugin {

    class RustHello : public PluginHost::IPlugin, public PluginHost::JSONRPC {
    public:
        RustHello()
            : JSONRPC()
        {
            Register<void, Core::JSON::String>(_T("hello"),
                &RustHello::Hello, this);

            Register<void, Core::JSON::String>(_T("wasm_add"),
                &RustHello::WasmAdd, this);
        }

        ~RustHello() override = default;

        // IPlugin
        const string Initialize(PluginHost::IShell* service) override;
        void Deinitialize(PluginHost::IShell* service) override;
        string Information() const override;

        // JSON-RPC handlers – NOTE: no qualification here
        uint32_t Hello(Core::JSON::String& response);
        uint32_t WasmAdd(Core::JSON::String& response);

        BEGIN_INTERFACE_MAP(RustHello)
        INTERFACE_ENTRY(PluginHost::IPlugin)
        INTERFACE_ENTRY(PluginHost::IDispatcher)
        END_INTERFACE_MAP

    private:
        PluginHost::IShell* _service{ nullptr };
    };

    // ===== inline impls live here, still in the header =====

    inline const string RustHello::Initialize(PluginHost::IShell* service)
    {
        _service = service;
        return string(); // success
    }

    inline void RustHello::Deinitialize(PluginHost::IShell* /*service*/)
    {
    }

    inline string RustHello::Information() const
    {
        return _T("Rust-backed hello plugin with WASM");
    }

    inline uint32_t RustHello::Hello(Core::JSON::String& response)
    {
        char buf[128];
        rust_hello(buf, sizeof(buf));
        response = string(buf);
        return Core::ERROR_NONE;
    }

    inline uint32_t RustHello::WasmAdd(Core::JSON::String& response)
    {
        char buf[128];
        rust_wasm_add(buf, sizeof(buf));
        response = string(buf);
        return Core::ERROR_NONE;
    }
    inline uint32_t RustHello::WasmAddArgs(
        const Core::JSON::DecUInt32& a,
        const Core::JSON::DecUInt32& b,
        Core::JSON::String& response)
    {
        char buf[256];
        rust_wasm_add_args(a.Value(), b.Value(), buf, sizeof(buf));
        response = string(buf);
        return Core::ERROR_NONE;
    }

} // namespace Plugin
} // namespace WPEFramework
