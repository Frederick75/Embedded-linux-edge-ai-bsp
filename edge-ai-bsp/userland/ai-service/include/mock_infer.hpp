#pragma once
#include <cstdint>
#include <string>
#include <vector>
struct Detection { std::string label; float score; int x; int y; int w; int h; };
class MockInfer {
public:
    bool load(const std::string&){ return true; }
    std::vector<Detection> run(const uint8_t* data, size_t size, int width, int height){
        if(data && size && width>0 && height>0) return {{"person", 0.88f, width/4, height/4, width/3, height/2}};
        return {};
    }
};
