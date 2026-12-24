#pragma once

#include <nlohmann/json.hpp>

using json = nlohmann::json;

class JSONFile{
    public:
        json j;
        std::string name = "";

        void Load(const std::string& path);
        void Save(const std::string& path);

        bool exists(const std::vector<std::string>& names);
        json* get(const std::vector<std::string>& names);

        static bool Exists(json& j, const std::vector<std::string>& names);
        static json* Get(json& j, const std::vector<std::string>& names);
};
