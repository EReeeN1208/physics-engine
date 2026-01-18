//
// Created by erenk on 1/16/2026.
//

#ifndef CORE_H
#define CORE_H

#include "precision.h"
#include <stdio.h>

namespace physics_engine {

    class Vector3 {
    public:
        real x;
        real y;
        real z;

        Vector3(): x(0), y(0), z(0) {}
        Vector3(const real x, const real y, const real z) : x(x), y(y), z(z) {}

        void invert() {
            x = -x;
            y = -y;
            z = -z;
        }
        real magnitude() const {
            return real_sqrt(x*x+y*y+z*z);
        }
        real squareMagnitude() const {
            return x*x+y*y+z*z;
        }
        void normalize() {
            real len = magnitude();
            if (len>0) {
                (*this) *= ((real)1)/len;
            }
        }

        Vector3 getNormalVector() const {
            real len = magnitude();
            if (len>0) {
                float k = 1/len;
                return Vector3 {x*k, y*k, z*k};
            }
            return Vector3();
        }

        bool isZero() {
            return squareMagnitude() == 0;
        }

        void clear() {
            x = 0.0;
            y = 0.0;
            z = 0.0;
        }

        void debugPrint() const {
            printf("x:%f, y:%f, z:%f\n", x, y, z);
        }

        void addScaledVector(const Vector3& v, const real scale) {
            x += scale * v.x;
            y += scale * v.y;
            z += scale * v.z;
        }


        // Returns the component product of this vector with vector v
        Vector3 componentProduct (const Vector3& v) const {
            return Vector3 {x*v.x, y*v.y, z*v.z};
        }

        // Sets the current vector to its component product with vector
        void componentProductUpdate (const Vector3& v) {
            x *= v.x;
            y *= v.y;
            z *= v.z;
        }

        // Returns the dot product of this vector with vector v
        // Also called scaler product
        real dotProduct (const Vector3& v) const {
            return x*v.x + y*v.y + z*v.z;
        }

        // Returns the dot product of this vector with vector v
        // Also called scaler product
        real operator* (const Vector3& v) const {
            return x*v.x + y*v.y + z*v.z;
        }


        // Returns the cross product of this vector with vector v
        // Also called vector product
        Vector3 crossProduct (const Vector3& v) const {
            return Vector3 {y*v.z - z*v.y, z*v.x - x*v.z, x*v.y - y*v.x};
        }

        // Returns the cross product of this vector with vector v
        // Also called vector product
        Vector3 operator% (const Vector3& v) const {
            return Vector3 {y*v.z - z*v.y, z*v.x - x*v.z, x*v.y - y*v.x};
        }

        // Sets the current vector to its cross product with vector v
        // Also called vector product
        void operator %= (const Vector3& v) {
            *this = crossProduct(v);
        }

        void operator*= (const real value) {
            x *= value;
            y *= value;
            z *= value;
        }

        Vector3 operator* (const real value) {
            return Vector3 {x*value, y*value, z*value};
        }

        void operator+= (const Vector3& v) {
            x += v.x;
            y += v.y;
            z += v.z;
        }

        Vector3 operator+ (const Vector3& v) {
            return Vector3 {x+v.x, y+v.y, z+v.z};
        }

        void operator-= (const Vector3& v) {
            x -= v.x;
            y -= v.y;
            z -= v.z;
        }

        Vector3 operator- (const Vector3& v) {
            return Vector3 {x-v.x, y-v.y, z-v.z};
        }

    private:
        // ReSharper disable once CppUninitializedNonStaticDataMember
        // inaccessible padding added to align data
        real pad{};
    };
}
#endif //CORE_H




