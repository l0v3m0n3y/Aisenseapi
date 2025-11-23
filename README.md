# Aisenseapi
api for aisenseapi.com site allows users to convert between various Unix time formats and human-readable date formats
# main
```cpp
#include "Aisenseapi.h"
#include <iostream>

int main() {
   Aisenseapi api;

    auto timestamp = api.get_timestamp().then([](json::value result) {
        std::cout << result<< std::endl;
    });
    timestamp.wait();
    
    return 0;
}
```

# Launch (your script)
```
g++ -std=c++11 -o main main.cpp -lcpprest -lssl -lcrypto -lpthread -lboost_system -lboost_chrono -lboost_thread
./main
```

