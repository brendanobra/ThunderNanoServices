#pragma once

#include "Module.h"
#include <interfaces/json/JsonData_TestPlugin.h> // or some existing JSON base, see note below

extern "C" {
    void rust_hello(char* buf, size_t len);
}

namespace WPEFramework {
namespace Plugin {

    class RustHello : public PluginHost::IPlugin, public PluginHost::JSONRPC {
    public:
        RustHello()
            : JSONRPC("1.0.0")
        {
            // no params, returns string
            Register<void, Core::JSON::String>(_T("hello"),
                &RustHello::Hello, this);
        }

        ~RustHello() override = default;

        // IPlugin
        const string Initialize(PluginHost::IShell* service) override {
            _service = service;
            return string(); // empty == success
        }
        void Deinitialize(PluginHost::IShell* /*service*/) override {
        }
        string Information() const override {
            return _T("Rust-backed hello plugin");
        }

        // JSON-RPC method: hello()
        void Hello(Core::JSON::String& response)
        {
            char buf[128];
            rust_hello(buf, sizeof(buf));
            response = string(buf);
        }

        BEGIN_INTERFACE_MAP(RustHello)
            INTERFACE_ENTRY(PluginHost::IPlugin)
            INTERFACE_ENTRY(PluginHost::IDispatcher)
        END_INTERFACE_MAP

    private:
        PluginHost::IShell* _service { nullptr };
    };

} // namespace Plugin
} // namespace WPEFramework

