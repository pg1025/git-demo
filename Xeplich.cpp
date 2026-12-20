#include <iostream>
#include "XepLich.h"
#include "LopHocPhan.h"
#include "PhongHoc.h"

using namespace std;

// Ham khoi tao
XepLich::XepLich() {
    soLop = 0;
}

// Tao do thi: hai lop trung tiet hoc thi co canh noi
void XepLich::taoDoThi(const vector<LopHocPhan*>& dsLop) {
    for (int i = 0; i < soLop; i++) {
        for (int j = 0; j < soLop; j++) {
            if (i == j) {
                xungDot[i][j] = false;
            }
            else {
                xungDot[i][j] = dsLop[i]->getTietHoc().trungTiet(dsLop[j]->getTietHoc());
            }
        }
    }
}

// Lop i dung duoc phong p neu khong co lop nao trung gio da xep vao phong p
bool XepLich::phongDungDuoc(int i, int p) const {
    for (int j = 0; j < soLop; j++) {
        if (xungDot[i][j] && mau[j] == p) {
            return false;
        }
    }
    return true;
}

// Xep phong bang thuat toan to mau tham lam
int XepLich::xepLich(const vector<LopHocPhan*>& dsLop,
                     const vector<PhongHoc*>& dsPhong) {
    soLop = dsLop.size();

    if (soLop > MAX_LOP) {
        cout << "Qua nhieu lop, chi xep " << MAX_LOP << " lop dau tien!\n";
        soLop = MAX_LOP;
    }

    // Buoc 1: tat ca lop chua co mau
    for (int i = 0; i < soLop; i++) {
        mau[i] = -1;
        dsLop[i]->setMaPhong("");
    }

    // Buoc 2: tao do thi xung dot
    taoDoThi(dsLop);

    // Buoc 3: moi lop thu lan luot tung phong (tung mau)
    int soLopDaXep = 0;

    for (int i = 0; i < soLop; i++) {
        for (int p = 0; p < dsPhong.size(); p++) {
            // Phong phai phu hop (loai phong, suc chua)
            if (!dsLop[i]->kiemTraXep(*dsPhong[p])) {
                continue;
            }

            // Phong khong bi lop trung gio chiem
            if (!phongDungDuoc(i, p)) {
                continue;
            }

            mau[i] = p;
            dsLop[i]->setMaPhong(dsPhong[p]->getMaPhong());
            soLopDaXep++;
            break;
        }
    }

    return soLopDaXep;
}
