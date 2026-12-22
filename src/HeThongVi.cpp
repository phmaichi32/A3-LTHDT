#include "HeThongVi.h"

#include <cctype>
#include <iostream>

#include "GiaoDichFactory.h"
#include "TienIch.h"

using namespace std;

static string chuyenChuThuong(const string& s) {
    string ketQua = s;
    for (char& c : ketQua) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return ketQua;
}

HeThongVi::HeThongVi()
    : demMaNguoiDung(1),
      demMaVi(1),
      tongSoDuDuKien(0),
      cheDoGiaLapLoi(false) {}

NguoiDung* HeThongVi::timHoacTaoNguoiDung(const string& hoTen) {
    string tenChuan = chuyenChuThuong(hoTen);

    for (const unique_ptr<NguoiDung>& nd : danhSachNguoiDung) {
        if (chuyenChuThuong(nd->getHoTen()) == tenChuan) {
            return nd.get();
        }
    }

    string maND = "ND" + to_string(demMaNguoiDung);
    demMaNguoiDung++;

    auto ndMoi = make_unique<NguoiDung>(maND, hoTen);
    NguoiDung* conTro = ndMoi.get();
    danhSachNguoiDung.push_back(move(ndMoi));
    return conTro;
}

void HeThongVi::thucThiGiaoDich(unique_ptr<GiaoDich> gd) {
    if (gd == nullptr) {
        throw LoiNghiepVu("GIAO_DICH_RONG", "Khong tao duoc giao dich.");
    }

    // Goi da hinh: khong can if/switch de phan biet Nap, NapTuThe, Rut hay Chuyen
    gd->thucHien();

    // Neu thucHien() khong nem loi -> luu giao dich va cap nhat tong du kien
    long long bienDong = gd->bienDongTongHeThong();
    string noiDung = gd->moTa();
    lichSu.themGiaoDich(move(gd));
    tongSoDuDuKien += bienDong;

    cout << "\n[THANH CONG] " << noiDung << "\n";
    doiChieuTongSoDu();
}

Vi* HeThongVi::taoVi(int loaiVi, const string& hoTenChuVi) {
    NguoiDung* chuVi = timHoacTaoNguoiDung(hoTenChuVi);

    string maVi = "V" + to_string(demMaVi);
    demMaVi++;

    unique_ptr<Vi> viMoi;
    if (loaiVi == 1) {
        viMoi = make_unique<ViCaNhan>(maVi, chuVi->getHoTen());
    } else if (loaiVi == 2) {
        viMoi = make_unique<ViDoanhNghiep>(maVi, chuVi->getHoTen());
    } else if (loaiVi == 3) {
        viMoi = make_unique<ViDoanhNghiepLon>(maVi, chuVi->getHoTen());
    } else {
        throw LoiNghiepVu("LOAI_VI_SAI", "Loai vi khong hop le (chi chon 1, 2 hoac 3).");
    }

    Vi* conTro = viMoi.get();
    danhSachVi.push_back(move(viMoi));
    chuVi->themVi(conTro);

    cout << "\n[THANH CONG] Da tao vi moi!\n";
    cout << "  " << *conTro << "\n";
    cout << "  Chu so huu: [" << chuVi->getMaNguoiDung() << "] " << chuVi->getHoTen() << "\n";
    cout << "  Quyen loi: " << conTro->moTaQuyenLoi() << "\n";
    return conTro;
}

int HeThongVi::soLuongVi() const {
    return static_cast<int>(danhSachVi.size());
}

Vi* HeThongVi::layViTheoChiSo(int chiSo) const {
    if (chiSo < 0 || chiSo >= static_cast<int>(danhSachVi.size())) {
        throw LoiNghiepVu("CHI_SO_VI_SAI", "Vi duoc chon khong ton tai.");
    }
    return danhSachVi[chiSo].get();
}

void HeThongVi::hienThiDanhSachVi() const {
    if (danhSachVi.empty()) {
        cout << "Chua co vi nao trong he thong.\n";
        return;
    }

    cout << "\n========== DANH SACH VI ==========\n";
    for (size_t i = 0; i < danhSachVi.size(); ++i) {
        cout << (i + 1) << ". " << *danhSachVi[i] << "\n";
    }
}

void HeThongVi::hienThiDanhSachNguoiDung() const {
    if (danhSachNguoiDung.empty()) {
        cout << "Chua co nguoi dung nao trong he thong.\n";
        return;
    }

    cout << "\n========== DANH SACH NGUOI DUNG ==========\n";
    for (const unique_ptr<NguoiDung>& nd : danhSachNguoiDung) {
        nd->hienThiThongTin();
    }
}

void HeThongVi::napTien(int chiSoVi, long long soTien) {
    Vi* vi = layViTheoChiSo(chiSoVi);
    thucThiGiaoDich(GiaoDichFactory::taoNap(vi, soTien));
}

void HeThongVi::napTienTuThe(int chiSoVi, long long soTien, const string& maThe) {
    Vi* vi = layViTheoChiSo(chiSoVi);
    thucThiGiaoDich(GiaoDichFactory::taoNapTuThe(vi, soTien, maThe));
}

void HeThongVi::rutTien(int chiSoVi, long long soTien) {
    Vi* vi = layViTheoChiSo(chiSoVi);
    thucThiGiaoDich(GiaoDichFactory::taoRut(vi, soTien));
}

void HeThongVi::chuyenTien(int chiSoNguon, int chiSoDich, long long soTien) {
    Vi* viNguon = layViTheoChiSo(chiSoNguon);
    Vi* viDich = layViTheoChiSo(chiSoDich);
    thucThiGiaoDich(GiaoDichFactory::taoChuyen(viNguon, viDich, soTien, cheDoGiaLapLoi));
}

void HeThongVi::hoanTacGanNhat() {
    long long thayDoi = lichSu.hoanTacGanNhat();
    tongSoDuDuKien += thayDoi;

    cout << "\n[THANH CONG] Da hoan tac giao dich gan nhat!\n";
    doiChieuTongSoDu();
}

void HeThongVi::xemLichSu() const {
    lichSu.hienThiTatCa();
}

void HeThongVi::xemSaoKeVi(int chiSoVi) const {
    Vi* vi = layViTheoChiSo(chiSoVi);

    cout << "\n========== SAO KE VI ==========\n";
    cout << "Ma vi: " << vi->getMaVi() << "\n";
    cout << "Chu vi: " << vi->getTenChu() << "\n";
    cout << "Loai vi: " << vi->loaiVi() << "\n";
    cout << "Quyen loi: " << vi->moTaQuyenLoi() << "\n";
    cout << "So du hien tai: " << dinhDangTien(vi->getSoDu()) << "\n";
    cout << "So du toi da: " << dinhDangTien(vi->soDuToiDa()) << "\n";
    cout << "Han muc ngay: " << dinhDangTien(vi->hanMucNgay()) << "\n";
    cout << "Da dung hom nay: " << dinhDangTien(vi->getDaDungTrongNgay()) << "\n";
    cout << "Han muc con lai: " << dinhDangTien(vi->getHanMucConLai()) << "\n";

    lichSu.hienThiTheoVi(vi->getMaVi());
    cout << "===============================\n";
}

void HeThongVi::doiChieuTongSoDu() const {
    long long tongThucTe = 0;
    for (const unique_ptr<Vi>& vi : danhSachVi) {
        tongThucTe += vi->getSoDu();
    }

    cout << "\n--- DOI CHIEU TONG SO DU ---\n";
    cout << "Tong du kien (Nap - Rut): " << dinhDangTien(tongSoDuDuKien) << "\n";
    cout << "Tong thuc te (cong cac vi): " << dinhDangTien(tongThucTe) << "\n";

    if (tongSoDuDuKien == tongThucTe) {
        cout << "Ket qua: KHOP - Khong co sai lech.\n";
    } else {
        cout << "CANH BAO: PHAT HIEN SAI LECH "
             << dinhDangTien(tongThucTe - tongSoDuDuKien) << "!\n";
    }
    cout << "----------------------------\n";
}

void HeThongVi::sangNgayMoi() {
    for (unique_ptr<Vi>& vi : danhSachVi) {
        vi->sangNgayMoi();
    }
    cout << "\n[THANH CONG] Da chuyen sang ngay moi. Han muc tat ca cac vi da duoc lam moi!\n";
}

void HeThongVi::batTatGiaLapLoi() {
    cheDoGiaLapLoi = !cheDoGiaLapLoi;
    cout << "\n[THONG BAO] Che do gia lap loi chuyen tien: "
         << (cheDoGiaLapLoi ? "BAT" : "TAT") << ".\n";
}

bool HeThongVi::dangBatGiaLapLoi() const {
    return cheDoGiaLapLoi;
}
