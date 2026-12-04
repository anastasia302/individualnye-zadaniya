#include <iostream>
#include <string>
using namespace std;
struct PRICE {
	string naz;
	string tip;
	double stoim;
};
int main() {
	PRICE a[10];
	int i, n, f = 0;
	double mx;
	cin >> n;
	for (i = 0;i < n;i++) {
		getline(cin >> ws, a[i].naz);
		getline(cin, a[i].tip);
		cin >> a[i].stoim;
	}
	string ztip;
	cin >> ztip;
	for (i = 0;i < n;i++) {
		if (f == 0 || a[i].stoim > mx) {
			mx = a[i].stoim;
			f = 1;
		}
	}
	for (i = 0;i < n;i++) {
		if (a[i].stoim != mx && a[i].tip == ztip)
			cout << a[i].naz << " ";
	}
	return 0;
}
