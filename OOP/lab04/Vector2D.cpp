/*
 * 3. Gorev:
 * operator- iki farkli sekilde tanimlanmistir:
 *   Vector2D operator-(const Vector2D& other) const;   (iki islenenli)
 *   Vector2D operator-() const;                        (tek islenenli)
 * Derleyici hangi fonksiyonun cagrilacagina parametre sayisina bakarak karar verir.
 * b - c ifadesinde operator- icin bir islenen daha (c) vardir, yani fonksiyona
 * 1 arguman gonderilir; bu yuzden parametreli (iki islenenli) fonksiyon cagrilir.
 * -b ifadesinde ise yalnizca tek islenen vardir, fonksiyona arguman gonderilmez;
 * bu yuzden parametresiz (tek islenenli) fonksiyon cagrilir.
 *
 * 4. Gorev:
 * 2 * v ifadesinde operator* in sol islenen 2 dir ve bu bir int tir, Vector2D
 * nesnesi degildir. Uye operator fonksiyonlari her zaman sol islenen olan nesne
 * uzerinde cagrilir (2.operator*(v) gibi), ancak int bir sinifin uye fonksiyonu
 * cagiramaz ve biz int sinifina uye fonksiyon ekleyemeyiz. Bu yuzden
 * operator*(int k, const Vector2D& v) uye olmayan (friend) bir fonksiyon
 * olarak yazilmak zorundadir.
 */

#include "Vector2D.h"

Vector2D::Vector2D() {
    x = 0;
    y = 0;
}

Vector2D::Vector2D(int x, int y) {
    this->x = x;
    this->y = y;
}

int Vector2D::getX() const {
    return x;
}

int Vector2D::getY() const {
    return y;
}

Vector2D Vector2D::operator+(const Vector2D& other) const {
    return Vector2D(x + other.x, y + other.y);
}

Vector2D Vector2D::operator-(const Vector2D& other) const {
    return Vector2D(x - other.x, y - other.y);
}

Vector2D Vector2D::operator-() const {
    return Vector2D(-x, -y);
}

int Vector2D::operator*(const Vector2D& other) const {
    return x * other.x + y * other.y;
}

bool Vector2D::operator==(const Vector2D& other) const {
    return x == other.x && y == other.y;
}

Vector2D& Vector2D::operator+=(const Vector2D& other) {
    x += other.x;
    y += other.y;
    return *this;
}

Vector2D Vector2D::operator*(int k) const {
    return Vector2D(x * k, y * k);
}

std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
    os << "(" << v.x << ", " << v.y << ")";
    return os;
}

Vector2D operator*(int k, const Vector2D& v) {
    return Vector2D(v.x * k, v.y * k);
}
