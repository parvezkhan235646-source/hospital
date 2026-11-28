#include<iostream>
#include<string>
#include<vector>
#include<unordered_map>
using namespace std;
class Patient{
    public:
    string name;
    int age;
    int patientId;
    string gender;
    string document_number;
    string bed_number;
    Patient (string name,int age,int patientId,string gender,string document_number ){
        this->name = name;
        this->age = age;
        this->patientId = patientId;
        this->gender = gender;
        this->document_number = document_number;
    }

};
class ward{
    public:
    int wardId;
    int totalBeds;
    int occupiedBeds;
    int availableBeds;
    vector<string>beds;
    unordered_map<string,bool> bedStatus;
    ward(int wardId,int totalBeds,string prefix):wardId(wardId),totalBeds(totalBeds),occupiedBeds(0),availableBeds(totalBeds){
        for(int i=0;i<totalBeds;i++){
            string bedNumber = prefix + to_string(i+1);
            beds.push_back(bedNumber);
            bedStatus[bedNumber] = false; 
        }
    }
    bool isAvailable(string bedNumber){
        auto it = bedStatus.find(bedNumber);
        if(it==bedStatus.end()) return false;
        else if(it->second==true) return false;
        else return true;
    }
    bool allocateBed(string bedNumber){
        if(isAvailable(bedNumber)){
            bedStatus[bedNumber] = true;
            occupiedBeds++;
            availableBeds--;
            return true;
        }
        else return false;
    }
    bool releaseBed(string bedNumber){
        auto it = bedStatus.find(bedNumber);
        if(it==bedStatus.end()) return false;
        else if(it->second==false) return false;
        else{
            bedStatus[bedNumber] = false;
            occupiedBeds--;
            availableBeds++;
            return true;
        }
    }
    virtual double calculateBill(int days,int EquipmentHours) = 0;
          
};
class GeneralWard:public ward{
    public:
    GeneralWard(int wardId,int totalBeds,string prefix):ward(wardId,totalBeds,prefix){

    }
    double calculateBill(int days,int EquipmentHours=0) override{
        double Bill = 500.00*days-(500.00*days*20/100);
        return Bill;
    }

};
class privateWard:public ward{
    public:
    privateWard(int wardId,int totalBeds,string prefix):ward(wardId,totalBeds,prefix){

    }
    double calculateBill(int days,int EquipmentHours=0) override{
        double BedCharge = 2000.00;
        double Roomservice=500;
        double Bill=BedCharge*days+Roomservice*days;
        return Bill;
    }

};
class IcuWard:public ward{
    public:
    IcuWard(int wardId,int totalBeds,string prefix):ward(wardId,totalBeds,prefix){

    }
    double calculateBill(int days,int EquipmentHours) override{
        double BedCharge = 5000.00;
        double EquipmentChargePerHour=1000;
        double Bill=BedCharge*days+EquipmentChargePerHour*EquipmentHours*days;
        return Bill;
    }

};
