#include "NguoiDung.h"

#include <iostream>

#include "TienIch.h"

using namespace std;

NguoiDung::NguoiDung(const string& ma, const string& ten)
    : maNguoiDung(ma), hoTen(ten) {}

const string& NguoiDung::getMaNguoiDung() const {
    return maNguoiDung;
}

const string& NguoiDung::getHoTen() const {
    return hoTen;
}

int NguoiDung::soLuongVi() const {
    return static_cast<int>(danhSachVi.size());
}

void NguoiDung::themVi(Vi* vi) {
    if (vi == nullptr) {
        return;
    }
    if (timVi(vi->getMaVi()) == nullptr) {
        danhSachVi.push_back(vi);
    }
}

Vi* NguoiDung::timVi(const string& maVi) const {
    for (Vi* vi : danhSachVi) {
        if (vi->getMaVi() == maVi) {
            return vi;
        }
    }
    return nullptr;
}

long long NguoiDung::tinhTongSoDu() const {
    long long tong = 0;
    for (const Vi* vi : danhSachVi) {
        tong += vi->getSoDu();
    }
    return tong;
}

void NguoiDung::hienThiThongTin() const {
    cout << "[" << maNguoiDung << "] " << hoTen
         << " | So vi: " << danhSachVi.size()
         << " | Tong so du: " << dinhDangTien(tinhTongSoDu()) << "\n";

    for (const Vi* vi : danhSachVi) {
        cout << "   - " << *vi << "\n";
    }
}
