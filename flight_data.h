#ifndef FLIGHT_DATA_H
#define FLIGHT_DATA_H
#include<string>
#include<vector>
#include<iostream>
class flight_data
{
public:
    struct Flight {
        std::string id;      // 航班号
        std::string from;    // 出发地
        std::string to;      // 目的地
        std::string time;    // 时间
    };

};

#endif // FLIGHT_DATA_H
