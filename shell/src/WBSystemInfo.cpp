#include "WBSystemInfo.hpp"

#include <fstream>
#include <string>


uint64_t WBSystemInfo::freeMemoryBytes()
{
    std::ifstream file("/proc/meminfo");

    std::string line;


    while(std::getline(file, line))
    {

        if(line.find("MemAvailable:") == 0)
        {

            uint64_t kb = 0;


            sscanf(
                line.c_str(),
                "MemAvailable: %lu kB",
                &kb
            );


            return kb * 1024;
        }

    }


    return 0;
}
