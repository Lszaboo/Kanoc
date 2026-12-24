#include "kanoc/jsonfile.hpp"

#include <cassert>
#include <fstream>
#include <ostream>
#include <sstream>
#include <string>

#include "kanoc/cmd_helpers.hpp"

void JSONFile::Load(const std::string& path){
    CMD_PRINT(CMD_BRACKETS(name, CMD_BOLDGREEN) << ": loading \"" << path << "\"...");
    std::ifstream fi(path);

    if (!fi.is_open()) {
        // File doesn't exist, start with empty json.
        j = {};
    }else{
        std::stringstream sstream;
        sstream << fi.rdbuf();
        j = json::parse(sstream.str());
    }

    fi.close();
}

void JSONFile::Save(const std::string& path){
    CMD_PRINT(CMD_BRACKETS(name, CMD_BOLDGREEN) << ": saving \"" << path << "\"...");
    std::ofstream f(path);

    std::string jsonStr = j.dump(4) + "\n";
    f << jsonStr;

    f.close();
}


bool JSONFile::exists(const std::vector<std::string>& names){
    return JSONFile::Exists(j, names);
}

json* JSONFile::get(const std::vector<std::string>& names){
    return JSONFile::Get(j, names);
}

bool JSONFile::Exists(json& j, const std::vector<std::string>& names){
    json* path = &j;

    for (const auto& name : names) {
        if (!path->contains(name)) {
            return false;
        }
        path = &((*path)[name]);
    }

    return true;
}

json* JSONFile::Get(json& j, const std::vector<std::string>& names){
    assert(JSONFile::Exists(j, names) && "Invalid json path!");

    json* path = &j;
    for (const auto& name : names) {
        path = &((*path)[name]);
    }
    return path;
}
