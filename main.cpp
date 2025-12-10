#include <iostream>
#include <stdexcept>
using namespace std;

int cmmdc(int a, int b) {
    while (b) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a > 0 ? a : -a;
}

class Fractie {
private:
    int num, den;

    void verifica() const {
        if (den == 0)
            throw runtime_error("Eroare: numitorul nu poate fi 0!");
    }

    void reduce() {
        int g = cmmdc(num, den);
        num /= g;
        den /= g;
        if (den < 0) {
            num = -num;
            den = -den;
        }
    }

public:
    Fractie(int n = 0, int d = 1) : num(n), den(d) {
        verifica();
        reduce();
    }

    operator double() const {
        return (double)num / den;
    }

    Fractie operator+(const Fractie& f) const {
        return Fractie(num * f.den + f.num * den, den * f.den);
    }

    Fractie operator-(const Fractie& f) const {
        return Fractie(num * f.den - f.num * den, den * f.den);
    }

    Fractie operator*(const Fractie& f) const {
        return Fractie(num * f.num, den * f.den);
    }

    Fractie operator/(const Fractie& f) const {
        if (f.num == 0)
            throw runtime_error("Impartire la 0!");
        return Fractie(num * f.den, den * f.num);
    }

    bool operator==(const Fractie& f) const { return num == f.num && den == f.den; }
    bool operator!=(const Fractie& f) const { return !(*this == f); }
    bool operator<(const Fractie& f)  const { return 1LL * num * f.den < 1LL * f.num * den; }
    bool operator>(const Fractie& f)  const { return 1LL * num * f.den > 1LL * f.num * den; }

    friend ostream& operator<<(ostream& out, const Fractie& f) {
        return out << f.num << "/" << f.den;
    }

    friend istream& operator>>(istream& in, Fractie& f) {
        in >> f.num >> f.den;
        f.verifica();
        f.reduce();
        return in;
    }
};

int main() {
    Fractie a, b;

    cout << "Introdu fractia a (numitor numarator): ";
    cin >> a;

    cout << "Introdu fractia b (numitor numarator): ";
    cin >> b;

    cout << "\n=== REZULTATE ===\n";
    cout << "a = " << a << "\n";
    cout << "b = " << b << "\n\n";

    cout << "a + b = " << a + b << "\n";
    cout << "a - b = " << a - b << "\n";
    cout << "a * b = " << a * b << "\n";
    cout << "a / b = " << a / b << "\n\n";

    cout << "a < b  = " << (a < b) << "\n";
    cout << "a > b  = " << (a > b) << "\n";
    cout << "a == b = " << (a == b) << "\n";
    cout << "a != b = " << (a != b) << "\n";


    cout << "Valoarea lui a ca double: " << (double)a << "\n";
    cout << "Valoarea lui b ca double: " << (double)b << "\n";

    return 0;
}
