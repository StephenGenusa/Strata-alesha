#include "runner/request.hpp"
#include "runner/control.hpp"
#include <iostream>
#include <optional>
#include <stdexcept>

int main() try {
    std::vector<int> ids;
    int tokens=0;
    std::optional<float> cvec_scale;
    auto parse=[&](const char* s){
        cvec_scale.reset();
        return glimmer::parse_request(s,32,202048,ids,tokens,&cvec_scale);
    };
    if(!parse(R"({"ids":[0,202047],"max_tokens":14})") ||
       tokens!=14 || ids!=std::vector<int>{0,202047} || cvec_scale.has_value())
        throw std::runtime_error("valid request");
    if(!parse(R"({"ids":[0,1],"max_tokens":4,"cvec_scale":0})") ||
       !cvec_scale.has_value() || *cvec_scale!=0.f)
        throw std::runtime_error("valid cvec_scale=0");
    if(!parse(R"({"ids":[0,1],"max_tokens":4,"cvec_scale":0.75})") ||
       !cvec_scale.has_value() || *cvec_scale!=0.75f)
        throw std::runtime_error("valid cvec_scale=0.75");
    if(!parse(R"({"ids":[0,1],"max_tokens":4,"cvec_scale":false})") ||
       !cvec_scale.has_value() || *cvec_scale!=0.f)
        throw std::runtime_error("valid cvec_scale=false");
    if(!parse(R"({"ids":[0,1],"max_tokens":4,"cvec_scale":true})") ||
       cvec_scale.has_value())
        throw std::runtime_error("valid cvec_scale=true");
    for(auto s:{"", "[]", "null", R"({"ids":[0]})",
                R"({"ids":[0,1],"max_tokens":15})", R"({"ids":[],"max_tokens":1})",
                R"({"ids":[202048],"max_tokens":1})", R"({"ids":[-1],"max_tokens":1})",
                R"({"ids":[0],"max_tokens":0})", R"({"ids":[0],"max_tokens":1.25})",
                R"({"ids":[0],"max_tokens":18446744073709551615})",
                R"({"ids":[0],"max_tokens":1,"cvec_scale":"on"})",
                R"({"ids":[0],"max_tokens":1,"unknown":1})"})
        if(parse(s)) throw std::runtime_error("invalid request accepted");
    if(!parse(R"({"ids":[0],"max_tokens":1})") || tokens!=1 || ids.size()!=1 || cvec_scale.has_value())
        throw std::runtime_error("state after invalid input");

    glimmer::Control v;
    v.load("","0.25","51:51");
    if(v.first!=51 || v.last!=51 || v.scale!=0.25f || !v.directions.empty())
        throw std::runtime_error("control settings");
    for(auto range:{"0:1","51:52","2:1","1","1:1:1","1:"}){
        try { v.load("","1",range); }
        catch(const std::runtime_error&) { continue; }
        throw std::runtime_error("invalid layer range accepted");
    }
    std::cout<<"request tests passed\n";
    return 0;
} catch(const std::exception& e) {
    std::cerr<<e.what()<<"\n";
    return 1;
}
