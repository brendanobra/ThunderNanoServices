#pragma once

#include "Module.h"

extern "C" {
    // Rust FFI function — implemented in your Rust crate.
    void rust_hello(char* buf, size_t len);
}

namespace WPEFramework {
namespace Plugin {

    class RustHello : public PluginHost::IPlugin, public PluginHost::JSONRPC {
    public:
        RustHello()
            : JSONRPC()          // IMPORTANT: this Thunder version uses the default ctor
            , _service(nullptr)
        {
            // JSON-RPC method: RustHello.1.hello
            Register<void, Core::JSON::String>(
                _T("hello"),
                &RustHello::Hello,
                this
            );
        }

        ~RustHello() override = default;

        //
        // IPlugin interface
        //
        const string Initialize(PluginHost::IShell* service) override
        {
            _service = service;
            return string();     // empty = success
        }

        void Deinitialize(PluginHost::IShell* /*service*/) override
        {
            // nothing to clean up
        }

        string Information() const override
        {
            return _T("Rust-backed Hello plugin");
        }

        //
        // JSON-RPC method implementation
        //
        uint32_t Hello(Core::JSON::String& response)
        {
            char buf[128] = {0};
            rust_hello(buf, sizeof(buf));
            response = string(buf);
            return Core::ERROR_NONE;
        }

        //
        // Required interface map
        //
        BEGIN_INTERFACE_MAP(RustHello)
            INTERFACE_ENTRY(PluginHost::IPlugin)
            INTERFACE_ENTRY(PluginHost::IDispatcher)
        END_INTERFACE_MAP

    private:
        PluginHost::IShell* _service;
    };

} // namespace Plugin
} // namespace WPEFramework

