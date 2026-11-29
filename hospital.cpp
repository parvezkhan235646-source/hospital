#include<iostream>
#include<string>
#include<vector>
#include<unordered_map>
using namespace std;
class ward;
class Patient;
class Hospital{
    public:
    vector<ward*> wards;
    vector<Patient> patients;
    void addWard(ward* w){
        wards.push_back(w);
    }
    bool addPatient(Patient p,int wardId){
        for(auto it:patients){
            if(it.patientId==p.patientId){
                cout<<"Patient with ID "<<p.patientId<<" already exists."<<endl;
                return false;
            }
        }
        for(auto it:wards){
            if(it->wardId==wardId){
                string bednumber=it->getAvailableBeds();
                if(bednumber=="No beds available"){
                    cout<<"No beds available in ward "<<wardId<<endl;
                    return false;
                }
                else{
                    p.bed_number=bednumber;
                    p.wardId=wardId;
                    it->allocateBed(bednumber);
                    patients.push_back(p);
                    return true;
                }
            }
        }
        return false;
      
    }
    bool dischargePatient(int patientId){
        for(int i=0;i<patients.size();i++){
            if(patients[i].patientId==patientId){
                int wardId=patients[i].wardId;
                string bednumber=patients[i].bed_number;
                for(auto it:wards){
                    if(it->wardId==wardId){
                        it->releaseBed(bednumber);
                        patients.erase(patients.begin()+i);
                        return true;
                    }
                }
            }
        }
        return false;
    }
    double generateBill(int patientId, int days, int equipmentHours = 0){
        for(auto it:patients){
            if(it.patientId==patientId){
                int wardId=it.wardId;
                for(auto w:wards){
                    if(w->wardId==wardId){
                        return w->calculateBill(days,equipmentHours);
                    }
                }
            }
        }
        return -1;
    }
    void displayPatients(){
        cout << "Patient List:" << endl;
        for (const auto& patient : patients) {
            cout << "Name: " << patient.name
                 << ", Age: " << patient.age
                 << ", Patient ID: " << patient.patientId
                 << ", Gender: " << patient.gender
                 << ", Document Number: " << patient.document_number
                 << ", Bed Number: " << patient.bed_number
                 << ", Ward ID: " << patient.wardId
                 << endl;
        }
    }
    void displayWardStatus(){
        cout << "Ward Status:" << endl;
        for (const auto& w : wards) {
            cout << "Ward ID: " << w->wardId
                 << ", Total Beds: " << w->totalBeds
                 << ", Occupied Beds: " << w->occupiedBeds
                 << ", Available Beds: " << w->availableBeds
                 << endl;
        }
    }
    void displayBedStatus(int wardId){
        for (const auto& w : wards) {
            if (w->wardId == wardId) {
                cout << "Bed Status for Ward ID: " << wardId << endl;
                for (const auto& bed : w->beds) {
                    cout << "Bed Number: " << bed
                         << ", Status: " << (w->bedStatus[bed] ? "Occupied" : "Available")
                         << endl;
                }
                return;
            }
        }
        cout << "Ward ID " << wardId << " not found." << endl;
    }
};
class Patient{
    public:
    string name;
    int age;
    int patientId;
    string gender;
    string document_number;
    string bed_number;
    int wardId;
    Patient (string name,int age,int patientId,string gender,string document_number ){
        wardId=0;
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
    virtual ~ward() = default;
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
    string getAvailableBeds(){
        for(string bed:beds){
            if(isAvailable(bed)){
                return bed;
            }
        }
        return "No beds available";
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
    virtual double calculateBill(int days,int EquipmentHours=0) = 0;
          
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
int main(){
    Hospital hospital;
    GeneralWard* generalWard = new GeneralWard(1, 10, "G");
    privateWard* PrivateWard = new privateWard(2, 5, "P");
    IcuWard* icuWard = new IcuWard(3, 3, "I");
    hospital.addWard(generalWard);
    hospital.addWard(PrivateWard);
    hospital.addWard(icuWard);
    Patient p1("John Doe", 30, 1, "Male", "123456789");
    Patient p2("Jane Smith", 25, 2, "Female", "987654321");
    Patient p3("Alice Johnson", 40, 3, "Female", "456789123");
    hospital.addPatient(p1,1);
    hospital.addPatient(p2,2);
    hospital.addPatient(p3,3);
    hospital.displayPatients();
    hospital.displayWardStatus();
    hospital.displayBedStatus(1);
    double bill = hospital.generateBill(1, 5);
    cout << "Bill for patient ID 1: $" << bill << endl;
    hospital.dischargePatient(1);
    hospital.displayPatients();
    hospital.displayWardStatus();
    delete generalWard;
    delete PrivateWard;
    delete icuWard;
}
