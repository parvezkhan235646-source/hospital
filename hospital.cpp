#include<iostream>
#include<string>
#include<vector>
#include<unordered_map>
using namespace std;
// class ward;
// class Patient;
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
        bed_number="";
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
class Hospital{
    public:
    vector<ward*> wards;
    vector<Patient> patients;
    void addWard(ward* w){
        wards.push_back(w);
    }
    void searchPatient(string name){
    for(const auto& p : patients){
        if(p.name == name){
            cout << "Patient Found!" << endl;
            cout << "Name: " << p.name << endl;
            cout << "Age: " << p.age << endl;
            cout << "Patient ID: " << p.patientId << endl;
            cout << "Gender: " << p.gender << endl;
            cout << "Bed Number: " << p.bed_number << endl;
            cout << "Ward ID: " << p.wardId << endl;
            return;
        }
    }
    cout << "Patient not found!" << endl;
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

    try{
        if(days <= 0){
            throw invalid_argument("Days must be greater than zero!");
        }

        if(equipmentHours < 0){
            throw invalid_argument("Equipment hours cannot be negative!");
        }

        for(auto it : patients){
            if(it.patientId == patientId){

                for(auto w : wards){
                    if(w->wardId == it.wardId){
                        return w->calculateBill(days, equipmentHours);
                    }
                }
            }
        }

        throw runtime_error("Patient not found!");
    }

    catch(const exception& e){
        cout << "Exception: " << e.what() << endl;
        return -1;
    }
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

int main() {
    Hospital hospital;
    int choice;

    while (true) {
        cout << "\n===== HOSPITAL MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Ward\n";
        cout << "2. Admit Patient\n";
        cout << "3. Discharge Patient\n";
        cout << "4. Generate Bill\n";
        cout << "5. Display Patients\n";
        cout << "6. Display Ward Status\n";
        cout << "7. Display Bed Status\n";
        cout << "8. Search Patient" << endl;
        cout << "9. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {

            case 1: {
                int wardType, wardId, totalBeds;

                cout << "1. General Ward\n";
                cout << "2. Private Ward\n";
                cout << "3. ICU Ward\n";
                cout << "Enter ward type: ";
                cin >> wardType;

                cout << "Enter Ward ID: ";
                cin >> wardId;

                cout << "Enter Total Beds: ";
                cin >> totalBeds;

                if (totalBeds <= 0 || wardId <= 0) {
                    cout << "Invalid Ward ID or bed count.\n";
                    break;
                }

                bool exists = false;
                // Duplicate ward ID check
                for (auto w : hospital.wards) {
                    if (w->wardId == wardId) {
                        exists = true;
                        break;
                    }
                }

                if (exists) {
                    cout << "Ward ID already exists.\n";
                    break;
                }

                switch (wardType) {
                    case 1:
                        hospital.addWard(
                            new GeneralWard(wardId, totalBeds, "G")
                        );
                        break;

                    case 2:
                        hospital.addWard(
                            new privateWard(wardId, totalBeds, "P")
                        );
                        break;

                    case 3:
                        hospital.addWard(
                            new IcuWard(wardId, totalBeds, "I")
                        );
                        break;

                    default:
                        cout << "Invalid ward type.\n";
                        break;
                }

                cout << "Ward added successfully.\n";
                break;
            }

            case 2: {
                string name, gender, document;
                int age, patientId, wardId;

                cout << "Enter Patient Name: ";
                cin.ignore();
                getline(cin, name);

                cout << "Enter Age: ";
                cin >> age;

                cout << "Enter Patient ID: ";
                cin >> patientId;

                cout << "Enter Gender: ";
                cin >> gender;

                cout << "Enter Document Number: ";
                cin >> document;

                cout << "Enter Ward ID: ";
                cin >> wardId;

                if (age <= 0 || patientId <= 0) {
                    cout << "Invalid patient details.\n";
                    break;
                }

                Patient p(name, age, patientId, gender, document);

                if (hospital.addPatient(p, wardId)) {
                    cout << "Patient admitted successfully.\n";
                } else {
                    cout << "Patient admission failed.\n";
                }

                break;
            }

            case 3: {
                int patientId;

                cout << "Enter Patient ID to discharge: ";
                cin >> patientId;

                if (hospital.dischargePatient(patientId)) {
                    cout << "Patient discharged successfully.\n";
                } else {
                    cout << "Patient not found or discharge failed.\n";
                }

                break;
            }

            case 4: {
                int patientId, days, equipmentHours;

                cout << "Enter Patient ID: ";
                cin >> patientId;

                cout << "Enter Number of Days: ";
                cin >> days;

                cout << "Enter Equipment Hours per Day (0 if not applicable): ";
                cin >> equipmentHours;

                if (days <= 0 || equipmentHours < 0) {
                    cout << "Invalid billing details.\n";
                    break;
                }

                double bill = hospital.generateBill(
                    patientId, days, equipmentHours
                );

                if (bill == -1) {
                    cout << "Patient not found.\n";
                } else {
                    cout << "Total Bill: Rs. " << bill << endl;
                }

                break;
            }

            case 5:
                hospital.displayPatients();
                break;

            case 6:
                hospital.displayWardStatus();
                break;

            case 7: {
                int wardId;
                cout << "Enter Ward ID: ";
                cin >> wardId;
                hospital.displayBedStatus(wardId);
                break;
            }
            case 8: {
                string name;
                cout << "Enter Patient Name to search: ";
                cin.ignore();
                getline(cin, name);
                hospital.searchPatient(name);
                break;
            }
            case 9:
                cout << "Exiting Hospital Management System.\n";

                for (auto w : hospital.wards) {
                    delete w;
                }

                return 0;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
}
