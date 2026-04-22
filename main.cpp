#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

string genereazaCNP() {
    string cnp = "";

    int sex = rand() % 2 + 1;
    int an = rand() % 100;
    int luna = rand() % 12 + 1;
    int zi = rand() % 28 + 1;

    cnp += to_string(sex);

    if (an < 10) cnp += "0";
    cnp += to_string(an);

    if (luna < 10) cnp += "0";
    cnp += to_string(luna);

    if (zi < 10) cnp += "0";
    cnp += to_string(zi);

    for (int i = 0; i < 6; i++) {
        cnp += to_string(rand() % 10);
    }

    return cnp;
}

int main() {
    srand(time(0));

    int opt;
    string cnp;

    cout << "Apasa 1 pentru CNP generat sau 0 pentru a introduce CNP: ";
    cin >> opt;

    if (opt == 1) {
        cnp = genereazaCNP();
        cout << "CNP-ul generat este: " << cnp << endl;
    } else {
        cout << "Introdu CNP (13 cifre): ";
        cin >> cnp;
    }

    int sex = cnp[0] - '0';
    int an = (cnp[1] - '0') * 10 + (cnp[2] - '0');
    int luna = (cnp[3] - '0') * 10 + (cnp[4] - '0');
    int zi = (cnp[5] - '0') * 10 + (cnp[6] - '0');

    if (sex == 1 || sex == 2) an += 1900;
    else if (sex == 5 || sex == 6) an += 2000;
    else an += 1900;

    cout << "Persoana s-a nascut la data de: "
         << zi << "/" << luna << "/" << an << endl;

    time_t now = time(0);
    tm *ltm = localtime(&now);

    int varsta = (1900 + ltm->tm_year) - an;

    if ((ltm->tm_mon + 1 < luna) ||
        (ltm->tm_mon + 1 == luna && ltm->tm_mday < zi)) {
        varsta--;
    }

    cout << "Varsta este: " << varsta << " ani." << endl;

    tm birth = {};
    birth.tm_mday = zi;
    birth.tm_mon = luna - 1;
    birth.tm_year = an - 1900;

    time_t birth_time = mktime(&birth);

    long long secunde = difftime(now, birth_time);

    cout << "Persoana a trait " << secunde << " secunde." << endl;

    return 0;
}
