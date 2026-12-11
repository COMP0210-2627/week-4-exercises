#pragma once
#include <array> 
#include <iostream> 
#include <cmath>
#include <stdexcept>

namespace VecUtils
{
    template<typename REAL, std::size_t N>
    std::array<REAL, N> zero()
    {
        std::array<REAL, N> z;
        z.fill(0);
        return z;
    }

    template<typename REAL, std::size_t N>
    REAL dot(const std::array<REAL, N> &v1, const std::array<REAL, N> &v2)
    {
        REAL dot = 0;
        for(std::size_t i = 0; i < N; i++)
        {
            dot += v1[i] * v2[i];
        }
        return dot;
    }

    template<typename REAL, std::size_t N, typename SCALAR>
    std::array<REAL, N> operator*(std::array<REAL, N> const& v, SCALAR x)
    {
        std::array<REAL, N> out;
        for(std::size_t i = 0; i < N; i++)
        {
            out[i] = v[i] * x;
        }
        return out;
    }

    template<typename REAL, std::size_t N, typename SCALAR>
    std::array<REAL, N> operator*(SCALAR x, std::array<REAL, N> const& v)
    {
        return operator*(v, x);
    }

    template<typename REAL, std::size_t N, typename SCALAR>
    std::array<REAL, N> operator/(std::array<REAL, N> const& v, SCALAR x)
    {
        std::array<REAL, N> out;
        for(std::size_t i = 0; i < N; i++)
        {
            out[i] = v[i] / x;
        }
        return out;
    }

    template<typename REAL, std::size_t N>
    std::array<REAL, N> operator+(std::array<REAL, N> const& v1, std::array<REAL, N> const &v2)
    {
        std::array<REAL, N> out;
        for(std::size_t i = 0; i < N; i++)
        {
            out[i] = v1[i] + v2[i];
        }
        return out;
    }

    template<typename REAL, std::size_t N>
    std::array<REAL, N>& operator+=(std::array<REAL, N>& v1, std::array<REAL, N> const &v2)
    {
        for(std::size_t i = 0; i < N; i++)
        {
            v1[i] += v2[i];
        }
        return v1;
    }

    template<typename REAL, std::size_t N>
    std::array<REAL, N>& operator-=(std::array<REAL, N>& v1, std::array<REAL, N> const &v2)
    {
        for(std::size_t i = 0; i < N; i++)
        {
            v1[i] -= v2[i];
        }
        return v1;
    }

    template<typename REAL, std::size_t N>
    std::array<REAL, N> operator-(std::array<REAL, N> const& v1, std::array<REAL, N> const &v2)
    {
        std::array<REAL, N> out;
        for(std::size_t i = 0; i < N; i++)
        {
            out[i] = v1[i] - v2[i];
        }
        return out;
    }

    template<typename REAL, std::size_t N>
    std::array<REAL, N> unit(const std::array<REAL, N> &v)
    {
        REAL magnitude = dot(v, v);
        if(magnitude == 0)
        {
            throw std::runtime_error("Vector with magnitude zero in norm");
        }
        return v / sqrt(magnitude);
    }

    template<typename REAL, std::size_t N>
    REAL sqrmag(const std::array<REAL, N> &v)
    {
        return dot(v, v);
    }

    template<typename REAL, std::size_t N>
    std::ostream& operator<<(std::ostream &os, const std::array<REAL, N> &v)
    {
        os << "(";
        for(std::size_t i = 0; i < N; i++)
        {
            os << v[i];
            if(i < (N-1)) os << ",";
        }
        os << ")";
        return os;
    }
}   