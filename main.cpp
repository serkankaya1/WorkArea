#include <iostream>
#include <limits>
#include <locale>
using namespace std;

class x {
private:
    double vizeNotu;
    double finalNotu;
    double odevNotu;
    double vizeEtki;
    double finalEtki;
    double odevEtki;
    double gecmeNotu;

public:
    x() : vizeNotu(-1), finalNotu(-1), odevNotu(-1), vizeEtki(0), finalEtki(0), odevEtki(0), gecmeNotu(0) {}

    void notlariAl() {
        while (true) {
            cout << "\nLütfen asagidaki bilgileri girin:\n";

            cout << "Vize notu (bilinmiyorsa -1 girin): ";
            cin >> vizeNotu;
            if (cin.fail() || vizeNotu < -1) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz bir giris yaptiniz. Lutfen tekrar deneyin.\n";
                continue;
            }

            cout << "Odev notu (odev yoksa -2 girin, bilinmiyorsa -1 girin): ";
            cin >> odevNotu;
            if (cin.fail() || (odevNotu < -2 || (odevNotu >= 0 && odevNotu > 100))) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz bir giris yaptiniz. Lutfen tekrar deneyin.\n";
                continue;
            }

            cout << "Final notu (bilinmiyorsa -1 girin): ";
            cin >> finalNotu;
            if (cin.fail() || finalNotu < -1) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz bir giris yaptiniz. Lutfen tekrar deneyin.\n";
                continue;
            }

            cout << "Vize yuzdesi (0 ile 100 arasinda bir deger): ";
            cin >> vizeEtki;
            if (cin.fail() || vizeEtki < 0 || vizeEtki > 100) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Lutfen 0 ile 100 arasinda gecerli bir yuzde girin.\n";
                continue;
            }

            if (odevNotu != -2) {  // Eger odev notu varsa, odev etkisini al
                cout << "Odevin yuzdesi (0 ile 100 arasinda bir deger): ";
                cin >> odevEtki;
                if (cin.fail() || odevEtki < 0 || odevEtki > 100) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Lutfen 0 ile 100 arasinda gecerli bir yuzde girin.\n";
                    continue;
                }
            } else {
                odevEtki = 0; // Odev yoksa etkisi sifir olacak
            }

            // Final etkisini otomatik olarak hesapla
            finalEtki = 100 - (vizeEtki + odevEtki);
            if (finalEtki < 0) {
                cout << "Hata: Vize ve odev etkilerinin toplami 100'u gecti. Lutfen yuzdeleri kontrol edin.\n";
                continue;
            }

            cout << "Gecme notu (0 ile 100 arasinda bir deger): ";
            cin >> gecmeNotu;
            if (cin.fail() || gecmeNotu < 0 || gecmeNotu > 100) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Lutfen 0 ile 100 arasinda gecerli bir gecme notu girin.\n";
                continue;
            }
            break;
        }
    }

    void alinmasiGerekenNotHesapla() {
        if (vizeNotu == -1 && finalNotu == -1) {
            cout << "\nVize ve final notu eksik. Hesaplama yapilamaz.\n";
            return;
        }

        if (odevNotu == -2) {
            // Odev yoksa, odev etkisini sifir kabul et
            alacagiNotHesapla();
        } else if (odevNotu == -1) {
            // Odev notu bilinmiyorsa, alinmasi gereken odev notunu hesapla
            double gerekenOdevNotu = (gecmeNotu - (vizeNotu * vizeEtki / 100) - (finalNotu * finalEtki / 100)) / (odevEtki / 100);
            if (gerekenOdevNotu < 0 || gerekenOdevNotu > 100) {
                cout << "Bu hedef icin odev notu gecersiz bir degerle ulasiyor. Lutfen girislerinizi kontrol edin.\n";
            } else {
                cout << "Alinmasi gereken odev notu: " << gerekenOdevNotu << endl;
            }
        } else {
            // Odev notu var, alacagi notu hesapla
            alacagiNotHesapla();
        }
    }

    void alacagiNotHesapla() {
        if (vizeNotu != -1 && finalNotu != -1) {
            double alacagiNot = (vizeNotu * vizeEtki / 100) + (finalNotu * finalEtki / 100) + (odevNotu * odevEtki / 100);
            cout << "\nAlacaginiz not: " << alacagiNot << endl;
            if (alacagiNot >= gecmeNotu) {
                cout << "Tebrikler! Dersi basariyla gectiniz.\n";
            } else {
                cout << "Maalesef, gecme notunu saglayamadiniz.\n";
            }
        } else {
            cout << "\nLutfen hem vize hem de final notunu giriniz.\n";
        }
    }

    void vizeIcinGerekenNotHesapla() {
        if (finalNotu == -1) {
            cout << "\nFinal notu eksik. Vize icin gereken not hesaplanamaz.\n";
            return;
        }

        double gerekenVizeNotu = (gecmeNotu - (finalNotu * finalEtki / 100) - (odevNotu * odevEtki / 100)) / (vizeEtki / 100);
        if (gerekenVizeNotu > 100 || gerekenVizeNotu < 0)
            cout << "\nBu hedef icin vize notu gecersiz bir degerle ulasiyor. Lutfen girislerinizi kontrol edin.\n";
        else
            cout << "Vize icin gereken not: " << gerekenVizeNotu << endl;
    }

    void finalIcinGerekenNotHesapla() {
        if (vizeNotu == -1) {
            cout << "\nVize notu eksik. Final icin gereken not hesaplanamaz.\n";
            return;
        }

        double gerekenFinalNotu = (gecmeNotu - (vizeNotu * vizeEtki / 100) - (odevNotu * odevEtki / 100)) / (finalEtki / 100);
        if (gerekenFinalNotu > 100 || gerekenFinalNotu < 0)
            cout << "\nBu hedef icin final notu gecersiz bir degerle ulasiyor. Lutfen girislerinizi kontrol edin.\n";
        else
            cout << "Final icin gereken not: " << gerekenFinalNotu << endl;
    }

    void odevIcinGerekenNotHesapla() {
        if (odevNotu == -1) {
            cout << "\nOdev notu eksik. Odev icin gereken not hesaplanabilir.\n";
            double gerekenOdevNotu = (gecmeNotu - (vizeNotu * vizeEtki / 100) - (finalNotu * finalEtki / 100)) / (odevEtki / 100);
            if (gerekenOdevNotu < 0 || gerekenOdevNotu > 100) {
                cout << "Bu hedef icin odev notu gecersiz bir degerle ulasiyor. Lutfen girislerinizi kontrol edin.\n";
            } else {
                cout << "Odev icin gereken not: " << gerekenOdevNotu << endl;
            }
        } else {
            cout << "\nOdev notu zaten girilmis.\n";
        }
    }

    void hesapla() {
        if (vizeNotu == -1) {
            vizeIcinGerekenNotHesapla();
        } else if (finalNotu == -1) {
            finalIcinGerekenNotHesapla();
        } else if (odevNotu == -1) {
            odevIcinGerekenNotHesapla();
        } else {
            alinmasiGerekenNotHesapla();
        }
    }
};

int main() {
    // Türkçe karakterler için yerel ayarý set ediyoruz.
    setlocale(LC_ALL, "Turkish");

    bool devamEt = true;
    while (devamEt) {
        x notHesaplayici;
        notHesaplayici.notlariAl();

        // Otomatik hesaplama iþlemi
        notHesaplayici.hesapla();

        cout << "\nBaska bir hesaplama yapmak ister misiniz? (Evet icin '1', Hayir icin '0' girin): ";
        int secim;
        cin >> secim;

        if (secim == 0) {
            devamEt = false;
            cout << "Cikiliyor...\n";
        } else if (secim != 1) {
            cout << "Gecersiz giris. Program sonlaniyor.\n";
            devamEt = false;
        }
    }

    cout << "\nPowered by;\n";

cout << R"(
SSSSS   EEEEE  RRRRR   K   K  AAAAA   N   N     K   K  AAAAA   Y   Y   AAAAA
S       E      R    R  K  K   A   A   NN  N     K  K   A   A    Y Y    A   A
 SSS    EEEE   RRRRR   KKK    AAAAA   N N N     KKK    AAAAA     Y     AAAAA
    S   E      R   R   K  K   A   A   N  NN     K  K   A   A     Y     A   A
SSSS    EEEEE  R    R  K   K  A   A   N   N     K   K  A   A     Y     A   A


)" << endl;



    return 0;
}

