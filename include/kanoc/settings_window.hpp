#pragma once

#include "kanoc/jsonfile.hpp"

class SettingsWindow{
    public:
        JSONFile jfile;

        void Load();

        bool BeginUpdate();
        void EndUpdate();

        void Save();
    protected:

};
