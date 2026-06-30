#include <iostream>
#include <iomanip>
#include <string>
#include <queue>

using namespace std;

const int MAX = 100;

struct Alat{
    string kode;
    string nama;
    int harga;
    int stok;
};

struct Transaksi{
    string namaPenyewa;
    string kodeAlat;
    string namaAlat;
    int jumlah;
    int hari;
    int total;
    int denda;

    Transaksi* next;
};

Alat alat[MAX];

int jumlahAlat = 0;

Transaksi* head = NULL;

queue<string> waitingList;

int totalPendapatan = 0;

int cariAlat(string kode){

    for(int i=0;i<jumlahAlat;i++){

        if(alat[i].kode==kode)
            return i;
    }

    return -1;

}

void tambahAlat(){

    cout<<"\nKode : ";
    cin>>alat[jumlahAlat].kode;

    cin.ignore();

    cout<<"Nama : ";
    getline(cin,alat[jumlahAlat].nama);

    cout<<"Harga/hari : ";
    cin>>alat[jumlahAlat].harga;

    cout<<"Stok : ";
    cin>>alat[jumlahAlat].stok;

    jumlahAlat++;

    cout<<"\nData berhasil ditambahkan\n";

}

void tampilAlat(){

    cout<<"\n=== DATA ALAT ===\n";

    for(int i=0;i<jumlahAlat;i++){

        cout<<alat[i].kode<<" | "
            <<alat[i].nama<<" | "
            <<alat[i].harga<<" | "
            <<alat[i].stok<<endl;

    }

}

void hapusAlat(){

    string kode;

    cout<<"Kode : ";
    cin>>kode;

    int idx = cariAlat(kode);

    if(idx==-1){

        cout<<"Tidak ditemukan\n";
        return;

    }

    for(int i=idx;i<jumlahAlat-1;i++){

        alat[i]=alat[i+1];

    }

    jumlahAlat--;

    cout<<"Data dihapus\n";

}

void cariData(){

    string kode;

    cout<<"Kode : ";
    cin>>kode;

    int idx=cariAlat(kode);

    if(idx==-1){

        cout<<"Tidak ditemukan\n";
        return;

    }

    cout<<"\n";

    cout<<"Nama : "<<alat[idx].nama<<endl;
    cout<<"Harga : "<<alat[idx].harga<<endl;
    cout<<"Stok : "<<alat[idx].stok<<endl;

}

void tambahRiwayat(Transaksi* baru){

    if(head==NULL){

        head=baru;

    }

    else{

        Transaksi* temp=head;

        while(temp->next!=NULL){

            temp=temp->next;

        }

        temp->next=baru;

    }

}

void sewa(){

    string kode;

    int jumlah;
    int hari;

    cin.ignore();

    Transaksi* baru=new Transaksi();

    cout<<"Nama penyewa : ";
    getline(cin,baru->namaPenyewa);

    cout<<"Kode alat : ";
    cin>>kode;

    int idx=cariAlat(kode);

    if(idx==-1){

        cout<<"Tidak ditemukan\n";
        return;

    }

    cout<<"Jumlah : ";
    cin>>jumlah;

    if(jumlah>alat[idx].stok){

        cout<<"\nStok habis\n";

        waitingList.push(baru->namaPenyewa);

        cout<<"Masuk waiting list\n";

        delete baru;

        return;

    }

    cout<<"Lama sewa : ";
    cin>>hari;

    alat[idx].stok-=jumlah;

    baru->kodeAlat=alat[idx].kode;
    baru->namaAlat=alat[idx].nama;
    baru->jumlah=jumlah;
    baru->hari=hari;

    baru->total=
    alat[idx].harga*
    jumlah*
    hari;

    baru->denda=0;

    baru->next=NULL;

    totalPendapatan+=baru->total;

    tambahRiwayat(baru);

    cout<<"\nBerhasil disewa\n";

    cout<<"Total : "
    <<baru->total<<endl;

}

void pengembalian(){

    string kode;

    int telat;

    cout<<"Kode alat : ";
    cin>>kode;

    int idx=cariAlat(kode);

    if(idx==-1){

        cout<<"Tidak ada\n";
        return;

    }

    int jumlah;

    cout<<"Jumlah kembali : ";
    cin>>jumlah;

    alat[idx].stok+=jumlah;

    cout<<"Hari keterlambatan : ";
    cin>>telat;

    int denda=telat*20000;

    cout<<"\nDenda : "
        <<denda<<endl;

    if(!waitingList.empty()){

        cout<<"\nAntrian berikutnya : "
            <<waitingList.front()
            <<endl;

        waitingList.pop();

    }

}

void riwayat(){

    Transaksi* temp=head;

    cout<<"\n=== RIWAYAT ===\n";

    while(temp!=NULL){

        cout<<"\n";

        cout<<"Penyewa : "
        <<temp->namaPenyewa
        <<endl;

        cout<<"Alat : "
        <<temp->namaAlat
        <<endl;

        cout<<"Jumlah : "
        <<temp->jumlah
        <<endl;

        cout<<"Hari : "
        <<temp->hari
        <<endl;

        cout<<"Total : "
        <<temp->total
        <<endl;

        temp=temp->next;

    }

}

void laporan(){

    cout<<"\n=== LAPORAN ===\n";

    cout<<"Pendapatan : "
        <<totalPendapatan
        <<endl;

}

void dataAwal(){
    alat[0]={"T001","Tenda 2 Orang",50000,10};
    alat[1]={"T002","Tenda 4 Orang",80000,5};
    alat[2]={"SB01","Sleeping Bag",25000,15};
    alat[3]={"CM01","Kompor Camping",30000,8};
    jumlahAlat=4;
}

int main(){
    dataAwal();

int pilih;
    do{
        cout<<"\n";
        cout<<"=====================\n";
        cout<<"PERSEWAAN CAMPING\n";
        cout<<"=====================\n";

        cout<<"1 Tambah Alat\n";
        cout<<"2 Hapus Alat\n";
        cout<<"3 Cari Alat\n";
        cout<<"4 Tampilkan Alat\n";
        cout<<"5 Penyewaan\n";
        cout<<"6 Pengembalian\n";
        cout<<"7 Riwayat\n";
        cout<<"8 Laporan\n";
        cout<<"0 Keluar\n";

        cout<<"\nPilihan : ";
        cin>>pilih;

        switch(pilih){

        case 1:
        tambahAlat();
        break;

        case 2:
        hapusAlat();
        break;

        case 3:
        cariData();
        break;

        case 4:
        tampilAlat();
        break;

        case 5:
        sewa();
        break;

        case 6:
        pengembalian();
        break;

        case 7:
        riwayat();
        break;

        case 8:
        laporan();
        break;

        case 0:
        cout<<"Terima kasih\n";
        break;

        default:
        cout<<"Pilihan salah\n";
    }
}while(pilih!=0);
}