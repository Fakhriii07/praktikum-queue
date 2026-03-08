#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
using namespace std;

struct Service {
    string modelMobil;
    string merekMobil;
    string kendala;
    string montir;
    string tanggal;
    string namaCustomer;
    string nohp;
    Service* next;
};

struct Customer {
    string nama;
    int umur;
    string gender;
    string nohp;
    string alamat;

    Customer* next;
    Customer* prev;
};

Customer* headCustomer = NULL;
Customer* tailCustomer = NULL;

Service* headQueue = NULL;
Service* tailQueue = NULL;

Service* headDone = NULL;

string getTanggal() {
    time_t now = time(0);
    tm* ltm = localtime(&now);

    string bulan[]={"Jan","Feb","Mar","Apr","Mei","Jun","Jul","Agu","Sep","Okt","Nov","Des"};

    return to_string(ltm->tm_mday)+"-"+bulan[ltm->tm_mon]+"-"+to_string(1900+ltm->tm_year);
}

Customer* cariCustomer(string nama){
    Customer* scanner=headCustomer;
    while(scanner!=NULL){
        if(scanner->nama==nama) return scanner;
        scanner=scanner->next;
    }
    return NULL;
}

void tambahCustomer(string nama,int umur,string gender,string nohp,string alamat){
    Customer* baru=new Customer{nama,umur,gender,nohp,alamat,NULL,NULL};

    if(headCustomer==NULL){
        headCustomer=tailCustomer=baru;
    }else{
        tailCustomer->next=baru;
        baru->prev=tailCustomer;
        tailCustomer=baru;
    }
}

void enqueueService(Service* baru){
    if(headQueue==NULL){
        headQueue=tailQueue=baru;
    }else{
        tailQueue->next=baru;
        tailQueue=baru;
    }
}

void tambahDone(Service* data){
    data->next=headDone;
    headDone=data;
}

void saveToFile(){

    ofstream file("servis.txt");

    Service* temp;

    file<<"====== LOGNUTS SERVICE DATA ======\n\n";

    temp=headQueue;
    while(temp!=NULL){

        file<<"---QUEUE---\n";
        file<<"Nama        : "<<temp->namaCustomer<<endl;
        file<<"No HP       : "<<temp->nohp<<endl;
        file<<"Model Mobil : "<<temp->modelMobil<<endl;
        file<<"Merek Mobil : "<<temp->merekMobil<<endl;
        file<<"Kendala     : "<<temp->kendala<<endl;
        file<<"Montir      : "<<temp->montir<<endl;
        file<<"Tanggal     : "<<temp->tanggal<<endl;
        file<<"-----------------------\n";

        temp=temp->next;
    }

    temp=headDone;
    while(temp!=NULL){

        file<<"---DONE---\n";
        file<<"Nama        : "<<temp->namaCustomer<<endl;
        file<<"No HP       : "<<temp->nohp<<endl;
        file<<"Model Mobil : "<<temp->modelMobil<<endl;
        file<<"Merek Mobil : "<<temp->merekMobil<<endl;
        file<<"Kendala     : "<<temp->kendala<<endl;
        file<<"Montir      : "<<temp->montir<<endl;
        file<<"Tanggal     : "<<temp->tanggal<<endl;
        file<<"-----------------------\n";

        temp=temp->next;
    }

    file.close();
}

string ambilData(string line){
    return line.substr(line.find(":")+2);
}

void loadFromFile(){

    ifstream file("servis.txt");
    if(!file.is_open()) return;

    string line;

    while(getline(file,line)){

        if(line=="---QUEUE---" || line=="---DONE---"){

            string status=line;

            Service* baru=new Service;

            getline(file,line); baru->namaCustomer=ambilData(line);
            getline(file,line); baru->nohp=ambilData(line);
            getline(file,line); baru->modelMobil=ambilData(line);
            getline(file,line); baru->merekMobil=ambilData(line);
            getline(file,line); baru->kendala=ambilData(line);
            getline(file,line); baru->montir=ambilData(line);
            getline(file,line); baru->tanggal=ambilData(line);

            getline(file,line); // garis --------

            baru->next=NULL;

            if(status=="---QUEUE---") enqueueService(baru);
            else tambahDone(baru);
        }
    }

    file.close();
}

void saveCustomer(){

    ofstream file("pelanggan.txt");

    Customer* temp=headCustomer;

    while(temp!=NULL){

        file<<temp->nama<<endl;
        file<<temp->umur<<endl;
        file<<temp->gender<<endl;
        file<<temp->nohp<<endl;
        file<<temp->alamat<<endl;
        file<<"---"<<endl;

        temp=temp->next;
    }

    file.close();
}

void loadCustomer(){

    ifstream file("pelanggan.txt");
    if(!file.is_open()) return;

    string nama,gender,nohp,alamat,line;
    int umur;

    while(true){

        if(!getline(file,nama)) break;

        file>>umur;
        file.ignore();

        getline(file,gender);
        getline(file,nohp);
        getline(file,alamat);
        getline(file,line);

        tambahCustomer(nama,umur,gender,nohp,alamat);
    }

    file.close();
}

void servisBaru(){
    string nama,gender,nohp,alamat;
    string model,merek,kendala,montir;
    int umur,pilihMontir;

    cout<<"Nama Pelanggan : ";
    getline(cin,nama);

    Customer* cust=cariCustomer(nama);

    if(cust==NULL){
        cout<<"Umur   : ";cin>>umur;cin.ignore();
        cout<<"Gender : ";getline(cin,gender);
        cout<<"No HP  : ";getline(cin,nohp);
        cout<<"Alamat : ";getline(cin,alamat);

        tambahCustomer(nama,umur,gender,nohp,alamat);
        saveCustomer();
        cust=cariCustomer(nama);
    }

    cout<<"Model Mobil : ";
    getline(cin,model);

    cout<<"Merek Mobil : ";
    getline(cin,merek);

    cout<<"Kendala : ";
    getline(cin,kendala);

    cout<<"Pilih Montir\n1.Suby\n2.Farhan\n3.Dimas\n4.Aldo\n5.Rafi\nPilihan:";
    cin>>pilihMontir;
    cin.ignore();

    if(pilihMontir==1) montir="Suby";
    else if(pilihMontir==2) montir="Farhan";
    else if(pilihMontir==3) montir="Dimas";
    else if(pilihMontir==4) montir="Aldo";
    else montir="Rafi";

    Service* baru=new Service{
        model,
        merek,
        kendala,
        montir,
        getTanggal(),
        nama,
        cust->nohp,
        NULL
    };

    enqueueService(baru);

    saveToFile();

    cout<<"\nServis berhasil ditambahkan!\n";
}

void semuaServis(){
    Service* scanner=headQueue;

    cout<<"====== Services ======\n";

    while(scanner!=NULL){
        cout<<"Model Mobil      : "<<scanner->modelMobil<<endl;
        cout<<"Merek Mobil      : "<<scanner->merekMobil<<endl;
        cout<<"Kendala          : "<<scanner->kendala<<endl;
        cout<<"Montir           : "<<scanner->montir<<endl;
        cout<<"Tanggal Masuk    : "<<scanner->tanggal<<endl;
        cout<<"Nama Pelanggan   : "<<scanner->namaCustomer<<endl;
        cout<<"No Telp Pelanggan: "<<scanner->nohp<<endl;
        cout<<"=========================\n";
        scanner=scanner->next;
    }
}

void riwayatCustomer(){
    string nama;

    cout<<"====== Riwayat Servis Anda ======\n";
    cout<<"Masukkan Nama: ";
    getline(cin,nama);

    Service* scanner=headDone;

    cout<<"====== Services ======\n";

    while(scanner!=NULL){
        if(scanner->namaCustomer==nama){
            cout<<"Model Mobil      : "<<scanner->modelMobil<<endl;
            cout<<"Merek Mobil      : "<<scanner->merekMobil<<endl;
            cout<<"Kendala          : "<<scanner->kendala<<endl;
            cout<<"Montir           : "<<scanner->montir<<endl;
            cout<<"Tanggal Masuk    : "<<scanner->tanggal<<endl;
            cout<<"Nama Pelanggan   : "<<scanner->namaCustomer<<endl;
            cout<<"No Telp Pelanggan: "<<scanner->nohp<<endl;
            cout<<"=========================\n";
        }
        scanner=scanner->next;
    }

    cout<<"Press any key to go back...";
    cin.get();
}

void riwayatMontir(){

    int pilih;
    string target;

    cout<<"====== Riwayat Kerja Montir ======\n";
    cout<<"1.Suby\n2.Farhan\n3.Dimas\n4.Aldo\n5.Rafi\n";
    cout<<"Pilihan: ";
    cin>>pilih;
    cin.ignore();

    if(pilih==1) target="Suby";
    else if(pilih==2) target="Farhan";
    else if(pilih==3) target="Dimas";
    else if(pilih==4) target="Aldo";
    else target="Rafi";

    Service* scanner=headDone;

    cout<<"\n====== Jobs "<<target<<" ======\n";

    while(scanner!=NULL){

        if(scanner->montir==target){

            cout<<"Model Mobil      : "<<scanner->modelMobil<<endl;
            cout<<"Merek Mobil      : "<<scanner->merekMobil<<endl;
            cout<<"Kendala          : "<<scanner->kendala<<endl;
            cout<<"Montir           : "<<scanner->montir<<endl;
            cout<<"Tanggal Masuk    : "<<scanner->tanggal<<endl;
            cout<<"Nama Pelanggan   : "<<scanner->namaCustomer<<endl;
            cout<<"No Telp Pelanggan: "<<scanner->nohp<<endl;
            cout<<"=========================\n";
        }

        scanner=scanner->next;
    }
}

void selesaikanService(){
    if(headQueue==NULL){
        cout<<"Tidak ada servis\n";
        return;
    }

    int pilih;
    string target;

    cout<<"====== Jobs Done ======\n";
    cout<<"1.Suby\n2.Farhan\n3.Dimas\n4.Aldo\n5.Rafi\nPilihan:";
    cin>>pilih;
    cin.ignore();

    if(pilih==1) target="Suby";
    else if(pilih==2) target="Farhan";
    else if(pilih==3) target="Dimas";
    else if(pilih==4) target="Aldo";
    else target="Rafi";

    Service* scanner=headQueue;
    Service* prev=NULL;

    while(scanner!=NULL){
        if(scanner->montir==target){

            cout<<"Model Mobil      : "<<scanner->modelMobil<<endl;
            cout<<"Merek Mobil      : "<<scanner->merekMobil<<endl;
            cout<<"Kendala          : "<<scanner->kendala<<endl;
            cout<<"Montir           : "<<scanner->montir<<endl;
            cout<<"Tanggal Masuk    : "<<scanner->tanggal<<endl;
            cout<<"Nama Pelanggan   : "<<scanner->namaCustomer<<endl;
            cout<<"No Telp Pelanggan: "<<scanner->nohp<<endl;

            string jawab;
            cout<<"Apakah servis ini sudah selesai?(yes/no):";
            getline(cin,jawab);

            if(jawab=="yes"){
                if(prev==NULL) headQueue=scanner->next;
                else prev->next=scanner->next;

                if(scanner==tailQueue) tailQueue=prev;

                tambahDone(scanner);
                saveToFile();
            }

            return;
        }

        prev=scanner;
        scanner=scanner->next;
    }

    cout<<"Tidak ada servis montir tersebut\n";
}

void menuAdmin(){
    int pilih;

    do{
        cout<<"\n====== Welcome to Lognuts ======\n";
        cout<<"1.Servis\n2.Pelanggan Baru\n3.Keluar\n";
        cout<<"Pilihan:";
        cin>>pilih;
        cin.ignore();

        if(pilih==1){
            int sub;

            cout<<"1.Semua Servis Singkat\n2.Servis Baru\n3.Selesaikan Pekerjaan\n4.Riwayat Kerja Montir\n";
            cout<<"Pilihan:";
            cin>>sub;
            cin.ignore();

            if(sub==1) semuaServis();
            else if(sub==2) servisBaru();
            else if(sub==3) selesaikanService();
            else if(sub==4) riwayatMontir();
        }

        else if(pilih==2){
            string nama,nohp,alamat,gender;
            int umur;

            cout<<"Nama Pelanggan: ";
            getline(cin,nama);

            cout<<"No Telp Pelanggan: ";
            getline(cin,nohp);

            cout<<"Alamat: ";
            getline(cin,alamat);

            cout<<"Umur: ";
            cin>>umur;
            cin.ignore();

            cout<<"Gender: ";
            getline(cin,gender);

            tambahCustomer(nama,umur,gender,nohp,alamat);
            saveCustomer();

            cout<<"*Pelanggan baru telah terdaftar*\n";
        }

    }while(pilih!=3);
}

int main(){

    loadFromFile();
    loadCustomer();

    string input;

    while(true){
        cout<<"\n====== Welcome to Lognuts ======\n";
        cout<<"1.Antrian Servis\n";
        cout<<"2.Riwayat Servis Anda\n";
        cout<<"3.Keluar\n";
        cout<<"Pilihan:";

        getline(cin,input);

        if(input=="1") semuaServis();
        else if(input=="2") riwayatCustomer();
        else if(input=="3") break;
        else if(input=="adminacces8008") menuAdmin();
    }

    return 0;
}