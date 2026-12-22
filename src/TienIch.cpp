#include "TienIch.h"

#include <cctype>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

// ===================== LoiNghiepVu =====================

LoiNghiepVu::LoiNghiepVu(const string& thongBao)
    : runtime_error(thongBao), maLoi("NGHIEP_VU") {}

LoiNghiepVu::LoiNghiepVu(const string& ma, const string& thongBao)
    : runtime_error(thongBao), maLoi(ma) {}

const string& LoiNghiepVu::getMaLoi() const {
    return maLoi;
}

// ===================== Ham tien ich =====================

string dinhDangTien(long long soTien) {
    bool am = (soTien < 0);
    unsigned long long triTuyetDoi;

    // Tranh tran so neu soTien la gia tri am nho nhat cua long long
    if (am) {
        triTuyetDoi = static_cast<unsigned long long>(-(soTien + 1)) + 1ULL;
    } else {
        triTuyetDoi = static_cast<unsigned long long>(soTien);
    }

    string chuoiSo = to_string(triTuyetDoi);
    string ketQua;
    int dem = 0;

    for (int i = static_cast<int>(chuoiSo.size()) - 1; i >= 0; --i) {
        ketQua = chuoiSo[i] + ketQua;
        dem++;
        if (dem == 3 && i > 0) {
            ketQua = '.' + ketQua;
            dem = 0;
        }
    }

    if (am) {
        ketQua = '-' + ketQua;
    }
    return ketQua + " VND";
}

string layThoiGianHienTai() {
    time_t bayGio = time(nullptr);
    tm* t = localtime(&bayGio);
    if (t == nullptr) {
        return "Khong xac dinh";
    }

    stringstream ss;
    ss << put_time(t, "%d/%m/%Y %H:%M:%S");
    return ss.str();
}

string catKhoangTrang(const string& chuoi) {
    size_t dau = 0;
    while (dau < chuoi.size() && isspace(static_cast<unsigned char>(chuoi[dau]))) {
        dau++;
    }

    size_t cuoi = chuoi.size();
    while (cuoi > dau && isspace(static_cast<unsigned char>(chuoi[cuoi - 1]))) {
        cuoi--;
    }

    return chuoi.substr(dau, cuoi - dau);
}

string docDong() {
    string dong;
    if (!getline(cin, dong)) {
        cin.clear();
        return "";
    }
    return dong;
}

string docChuoi(const string& loiMoi) {
    while (true) {
        cout << loiMoi;
        string s = catKhoangTrang(docDong());
        if (!s.empty()) {
            return s;
        }
        cout << "[Loi] Khong duoc de trong! Vui long nhap lai.\n";
    }
}

int docLuaChon(const string& loiMoi, int nhoNhat, int lonNhat) {
    while (true) {
        cout << loiMoi;
        string raw = catKhoangTrang(docDong());

        if (raw.empty()) {
            cout << "[Loi] Ban chua nhap lua chon! Chi nhap so tu "
                 << nhoNhat << " den " << lonNhat << ".\n";
            continue;
        }

        // Kiem tra tat ca ky tu phai la chu so (hoac dau '-' o dau neu nhoNhat < 0)
        bool hopLe = true;
        size_t batDau = 0;
        if (raw[0] == '-' && nhoNhat < 0 && raw.size() > 1) {
            batDau = 1;
        }
        for (size_t i = batDau; i < raw.size(); ++i) {
            if (!isdigit(static_cast<unsigned char>(raw[i]))) {
                hopLe = false;
                break;
            }
        }

        if (!hopLe) {
            cout << "[Loi] Chi duoc nhap so nguyen tu "
                 << nhoNhat << " den " << lonNhat << "!\n";
            continue;
        }

        try {
            long long giaTri = stoll(raw);
            if (giaTri >= nhoNhat && giaTri <= lonNhat) {
                return static_cast<int>(giaTri);
            }
        } catch (const out_of_range&) {
            // So qua lon -> bao nhap lai o ben duoi
        }

        cout << "[Loi] Lua chon ngoai pham vi! Chi chon tu "
             << nhoNhat << " den " << lonNhat << ".\n";
    }
}

// Kiem tra dinh dang so tien co dau cham ngan cach hop le (vd: 1.500.000)
// hoac viet lien khong dau cham (vd: 1500000).
static bool tachChuSoTienHopLe(const string& raw, string& chiChuSo) {
    if (raw.empty()) {
        return false;
    }

    chiChuSo.clear();

    // Truong hop khong co dau cham nao
    if (raw.find('.') == string::npos) {
        for (char c : raw) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }
        chiChuSo = raw;
        return true;
    }

    // Truong hop co dau cham: tach theo '.' va kiem tra nhom dau 1-3 so, nhom sau dung 3 so
    stringstream ss(raw);
    string nhom;
    bool laNhomDau = true;

    if (raw.front() == '.' || raw.back() == '.') {
        return false;
    }

    while (getline(ss, nhom, '.')) {
        if (nhom.empty()) {
            return false;
        }
        for (char c : nhom) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }

        if (laNhomDau) {
            if (nhom.size() > 3) {
                return false;
            }
            laNhomDau = false;
        } else {
            if (nhom.size() != 3) {
                return false;
            }
        }

        chiChuSo += nhom;
    }

    return !chiChuSo.empty();
}

long long docSoTien(const string& loiMoi) {
    while (true) {
        cout << loiMoi;
        string raw = catKhoangTrang(docDong());

        if (raw.empty()) {
            cout << "[Loi] So tien khong duoc de trong!\n";
            continue;
        }

        if (raw[0] == '-') {
            cout << "[Loi] So tien phai lon hon 0 (khong duoc am)!\n";
            continue;
        }

        string chiChuSo;
        if (!tachChuSoTienHopLe(raw, chiChuSo)) {
            cout << "[Loi] So tien khong hop le! Vi du dung: 500000 hoac 500.000\n";
            continue;
        }

        try {
            long long soTien = stoll(chiChuSo);
            if (soTien > 0) {
                return soTien;
            }
            cout << "[Loi] So tien phai lon hon 0!\n";
        } catch (const out_of_range&) {
            cout << "[Loi] So tien qua lon, vuot gioi han he thong!\n";
        }
    }
}
