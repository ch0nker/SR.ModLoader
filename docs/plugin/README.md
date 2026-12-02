# Services
- [Lua](./services/lua.md)

## How to get a service
You'll want to call the `get_service` function that will be applied to your metadata struct.
```cpp
int main() {
    // the struct name and service name are fake see the service docs for the actual structs you can use.
    ServiceStruct* service = metadata.get_service("ServiceName");
    if(!service) {
        std::cout << "[!] Failed to get service";
        return;
    }
    service->Function("Hello, World!");
}
```
