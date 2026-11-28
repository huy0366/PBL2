#include "src/Models/Date.h"
#include <iostream>
using namespace std;
int main()
{
    Date d1(1, 1, 2020);
    Date d2(1, 1, 2023);
    Date d3 = d2 - d1;
    cout << "d3: " << d3.get_day() << "/" << d3.get_month() << "/" << d3.get_year() << endl;
    return 0;
}