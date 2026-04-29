#include <iostream>
#include <iomanip>

using namespace std;

struct Islem {
    int id;
    int arrivingTime;
    int burstTime;
    int kalanSure;
    int complationTime;
};

void yazdir(Islem p[], int n, string algoritmaAdi) {
    cout << "\n---------------------------------\n";
    cout << algoritmaAdi << "Sonuclar : \n";
    cout << "ID\tAT\tBT\tCT\tTAT\tWT\n";

    double turnaroundtimeSonuc = 0;
    double waitingTimeSonuc = 0;

    for (int i = 0; i < n; i++) {
        int turnAroundTime = p[i].complationTime - p[i].arrivingTime;
        int waitingTime = turnAroundTime - p[i].burstTime;"";

        cout << p[i].id << "\t" << p[i].arrivingTime << "\t" << p[i].burstTime << "\t"
             << p[i].complationTime << "\t" << turnAroundTime << "\t" << waitingTime << endl;

        turnaroundtimeSonuc += turnAroundTime;
        waitingTimeSonuc += waitingTime;
    }
    cout << "Ortalama TAT: " << turnaroundtimeSonuc / n << endl;
    cout << "Ortalama WT: " << waitingTimeSonuc / n << endl;
    cout << "--------------------------------------------\n";
}

// SHORTEST JOB FIRST ALGORITMASI (SJF)
void sjf(Islem orjin[], int n) {
    Islem* p = new Islem[n];
    for (int i = 0; i < n; i++) {
        p[i] = orjin[i];
        p[i].complationTime = 0; 
    }

    int sure = 0;
    int tamamlananSayisi = 0;

    while (tamamlananSayisi < n) {
        int secilen = -1;
        int minSure = 99999999;

        for (int i = 0; i < n; i++) {
            bool bittiMi = (p[i].complationTime > 0);

            if (p[i].arrivingTime <= sure && !bittiMi) {
                if (p[i].burstTime < minSure) { 
                    minSure = p[i].burstTime;
                    secilen = i;
                }
            }
        }

        if (secilen != -1) {
            sure += p[secilen].burstTime;
            p[secilen].complationTime = sure;
            tamamlananSayisi++;
        } else {
            sure++;
        }
    }
    
    yazdir(p, n, "SJF ");
}

// ROUND ROBIN ALGORITMASI
void roundRobin(Islem orjin[], int n, int quantum) {
    Islem* p = new Islem[n];
    for (int i = 0; i < n; i++) {
        p[i] = orjin[i];
        p[i].kalanSure = p[i].burstTime;
        p[i].complationTime = 0;
    }

    int sure = 0;
    int tamamlananSayisi = 0;

    while (tamamlananSayisi < n) {
        bool islemYapildi = false;

        for (int i = 0; i < n; i++) {
            if (p[i].arrivingTime <= sure && p[i].kalanSure > 0) {
                islemYapildi = true;
                int calisacagiSure;

                if (p[i].kalanSure < quantum) {
                    calisacagiSure = p[i].kalanSure;
                } else {
                    calisacagiSure = quantum;
                }

                p[i].kalanSure -= calisacagiSure;
                sure += calisacagiSure;

                if (p[i].kalanSure == 0) {
                    p[i].complationTime = sure;
                    tamamlananSayisi++;
                }
            }
        }

        if (!islemYapildi) {
            sure++;
        }
    }

    yazdir(p, n, "Round Robin ");
}

int main() {
    int n, q;
    cout << "Islem sayisi: ";
    cin >> n;

    Islem* islemler = new Islem[n];

    for (int i = 0; i < n; i++) {
        islemler[i].id = i + 1;
        cout << "Islem " << i + 1 << " [AT BT]: ";
        cin >> islemler[i].arrivingTime >> islemler[i].burstTime;
        islemler[i].complationTime = 0;
    }

    cout << "Quantum: ";
    cin >> q;

    sjf(islemler, n);
    roundRobin(islemler, n, q);
    return 0;
}