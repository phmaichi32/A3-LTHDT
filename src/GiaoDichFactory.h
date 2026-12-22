#ifndef GIAO_DICH_FACTORY_H
#define GIAO_DICH_FACTORY_H

#include <memory>
#include <string>

#include "GiaoDich.h"

// Ap dung Factory Pattern: tap trung viec tao cac doi tuong giao dich vao mot noi duy nhat
class GiaoDichFactory {
public:
    static std::unique_ptr<GiaoDich> taoNap(Vi* vi, long long soTien);
    static std::unique_ptr<GiaoDich> taoNapTuThe(Vi* vi, long long soTien, const std::string& maThe);
    static std::unique_ptr<GiaoDich> taoRut(Vi* vi, long long soTien);
    static std::unique_ptr<GiaoDich> taoChuyen(Vi* viNguon, Vi* viDich, long long soTien, bool giaLapLoi);
};

#endif
