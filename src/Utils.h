#pragma once
#include <string>
#include <ctime>
#include <iostream>
using namespace std;
//for taking date
class DateTime {
    public:
        static string now() {
            time_t t = time(0);
            tm* ltm = localtime(&t);

            char buffer[40];
            strftime(buffer, sizeof(buffer), "%d-%m-%Y %I:%M %p", ltm);

            return string(buffer);
        }
};
