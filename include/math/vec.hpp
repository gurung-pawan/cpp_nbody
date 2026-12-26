#pragma once

#include <array>
#include <cmath>
#include <cstddef>
#include <ostream>
#include <type_traits>

namespace math {

template <typename T>
concept NumericType = std::is_arithmetic_v<T>;

template <NumericType T, std::size_t N>
class vec {
 private:
  static_assert(std::is_signed_v<T>, "vec: vec should be of signed type");

 public:
  static constexpr std::size_t dim() noexcept { return N; }

  constexpr T& operator[](std::size_t index) noexcept { return data[index]; }

  constexpr const T& operator[](std::size_t index) const noexcept {
    return data[index];
  }

  template <NumericType U>
  constexpr auto& operator+=(const vec<U, N>& other) {
    for (std::size_t i = 0; i < N; ++i)
      data[i] = static_cast<T>(data[i] + other[i]);
    return *this;
  }

  template <NumericType U>
  constexpr auto& operator-=(const vec<U, N>& other) {
    for (std::size_t i = 0; i < N; ++i)
      data[i] = static_cast<T>(data[i] - other[i]);
    return *this;
  }

  template <NumericType U>
  constexpr auto& operator*=(const U scalar) {
    for (std::size_t i = 0; i < N; ++i)
      data[i] = static_cast<T>(data[i] * scalar);
    return *this;
  }

  template <NumericType U>
  constexpr auto& operator*=(const vec<U, N>& other) {
    for (std::size_t i = 0; i < N; ++i)
      data[i] = static_cast<T>(data[i] * other[i]);
    return *this;
  }

  template <NumericType U>
  constexpr auto& operator/=(const U scalar) {
    for (std::size_t i = 0; i < N; ++i)
      data[i] = static_cast<T>(data[i] / scalar);
    return *this;
  }

  template <NumericType U>
  constexpr auto operator+(const vec<U, N>& other) const {
    using R = std::common_type_t<T, U>;
    vec<R, N> result{*this};
    result += other;
    return result;
  }

  template <NumericType U>
  constexpr auto operator*(const U scalar) const {
    using R = std::common_type_t<T, U>;
    vec<R, N> result{*this};
    result *= scalar;
    return result;
  }

  constexpr auto operator-() const {
    vec result{};
    for (std::size_t i = 0; i < N; ++i) result[i] = -data[i];
    return result;
  }

  template <NumericType U>
  constexpr auto operator-(const vec<U, N>& other) const {
    return (*this) + (-other);
  }

  template <NumericType U>
  constexpr auto operator/(const U scalar) const {
    using R = std::common_type_t<T, U>;
    vec<R, N> result{*this};
    result /= scalar;
    return result;
  }

  template <NumericType U>
  constexpr auto operator*(const vec<U, N>& other) const {
    using R = std::common_type_t<T, U>;
    vec<R, N> result{*this};
    result *= other;
    return result;
  }

  template <NumericType U>
  constexpr auto dot(const vec<U, N>& other) const {
    using R = std::common_type_t<T, U>;
    R result{};

    for (std::size_t i = 0; i < N; ++i) result += data[i] * other[i];

    return result;
  }

  T norm() const { return static_cast<T>(std::sqrt(dot(*this))); }

  template <NumericType U>
  friend constexpr auto operator*(const U scalar, const vec& v) {
    return v * scalar;
  }

  friend auto& operator<<(std::ostream& os, const vec& v) {
    os << '<';
    for (std::size_t i = 0; i < N; ++i) {
      if (i != 0) os << ", ";
      os << v[i];
    }
    os << '>';
    return os;
  }

  friend constexpr bool operator==(const vec&, const vec&) = default;

  constexpr vec() = default;

  template <NumericType... Args>
    requires(sizeof...(Args) == N)
  constexpr explicit(N == 1) vec(Args... args)
      : data{static_cast<T>(args)...} {}

  template <NumericType U>
  constexpr explicit vec(const vec<U, N>& other) {
    for (std::size_t i = 0; i < N; ++i) data[i] = static_cast<T>(other[i]);
  }

  constexpr T& x() noexcept requires (N >= 1) { return data[0]; }
  constexpr const T& x() const noexcept requires (N >= 1) { return data[0]; }

  constexpr T& y() noexcept requires (N >= 2) { return data[1]; }
  constexpr const T& y() const noexcept requires (N >= 2) { return data[1]; }

  constexpr T& z() noexcept requires (N >= 3) { return data[2]; }
  constexpr const T& z() const noexcept requires (N >= 3) { return data[2]; }

 private:
  std::array<T, N> data{};
};

/// Common abstractions
template <std::size_t N>
using vecf = vec<float, N>;

template <std::size_t N>
using veci = vec<int, N>;

template <std::size_t N>
using vecd = vec<double, N>;

using vec2f = vecf<2>;
using vec3f = vecf<3>;

using vec2i = veci<2>;
using vec3i = veci<3>;

using vec2d = vecd<2>;
using vec3d = vecd<3>;

}  // namespace mvec
