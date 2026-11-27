#include<iostream>
#include<string>
using namespace std;
class patient{
    public:
    string name;
    int age;
    int patientId;
    string gender;
    string document_number;
    string bed_number;

};
class ward{

};
class generalWard:public ward{

};
class IcuWard:public ward{

};
class privateWard:public ward{

};
