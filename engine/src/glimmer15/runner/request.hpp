#pragma once
#include <optional>
#include <string>
#include <vector>

namespace glimmer {
bool parse_request(const std::string& line,int capacity,int vocab,
                   std::vector<int>& ids,int& tokens,
                   std::optional<float>* cvec_scale=nullptr);
}
