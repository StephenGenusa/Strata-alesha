#include "request.hpp"
#include <cmath>
#include <nlohmann/json.hpp>

namespace glimmer {
bool parse_request(const std::string& line,int capacity,int vocab,
                   std::vector<int>& ids,int& tokens,
                   std::optional<float>* cvec_scale) {
    using json=nlohmann::json;
    if(cvec_scale) cvec_scale->reset();
    if(line.size()>size_t(capacity)*16+256) return false;
    auto j=json::parse(line,nullptr,false);
    if(!j.is_object() || !j.contains("ids") || !j.contains("max_tokens"))
        return false;
    const bool has_cvec=j.contains("cvec_scale");
    if(j.size()!=(has_cvec?3u:2u)) return false;
    std::optional<float> parsed_cvec;
    if(has_cvec){
        auto& cv=j.at("cvec_scale");
        if(cv.is_boolean()){
            if(!cv.get<bool>()) parsed_cvec=0.f;
        }else if(cv.is_number()){
            float v=cv.get<float>();
            if(!std::isfinite(v)) return false;
            parsed_cvec=v;
        }else return false;
    }
    auto& input=j.at("ids");
    auto& limit=j.at("max_tokens");
    if(!input.is_array() || input.empty() || !limit.is_number_unsigned() ||
       limit.get<uint64_t>()<1 || limit.get<uint64_t>()>16384) return false;
    tokens=limit.get<int>();
    if(input.size()+tokens+16>size_t(capacity)) return false;
    ids.clear();
    for(auto& id:input){
        if(!id.is_number_unsigned() || id.get<uint64_t>()>=uint64_t(vocab)) return false;
        ids.push_back(id.get<int>());
    }
    if(cvec_scale) *cvec_scale=parsed_cvec;
    return true;
}
}
