#include <bits/stdc++.h>
using namespace std;

const double PI = acos(-1);

void fastio() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
}

void fft(vector<complex<double>> & a, bool invert) {
    int n = a.size();
    if (n == 1) return;

    vector<complex<double>> a0(n / 2), a1(n / 2);
    for (int i = 0; 2 * i < n; i++) {
        a0[i] = a[2 * i];
        a1[i] = a[2 * i + 1];
    }

    fft(a0, invert);
    fft(a1, invert);

    double ang = 2 * PI / n * (invert ? -1 : 1);
    complex<double> w(1), wn(cos(ang), sin(ang));
    for (int i = 0; 2 * i < n; i++) {
        a[i] = a0[i] + w * a1[i];
        a[i + n / 2] = a0[i] - w * a1[i];
        if (invert) {
            a[i] /= 2;
            a[i + n / 2] /= 2;
        }
        w *= wn;
    }
}

int main() {
    fastio();
    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        int n;
        cin >> n;

        int x,y;
        vector<complex<double>> a(n + 1), b(n + 1);
        for (int i = 0; i <= n; i++) {
            cin >> x;
            a[i] = x;
        }
        for (int i = 0; i <= n; i++) {
            cin >> y;
            b[i] = y;
        }

        int sz = 1;
        int sizeab = (int)(a.size() + b.size()); 
        while (sz < sizeab) sz <<= 1;

        a.resize(sz);
        b.resize(sz);

        fft(a, false);
        fft(b, false);

        for (int i = 0; i < sz; i++) a[i] *= b[i];

        fft(a, true);

        vector<long long> result(sz);
        for (int i = 0; i < sz; i++)
            result[i] = llround(a[i].real());

        for (int i = 0; i <= 2 * n; i++) {
            cout << result[i] << (i == 2 * n ? "" : " ");
        }
        cout << "\n";
    }
    return 0;
}