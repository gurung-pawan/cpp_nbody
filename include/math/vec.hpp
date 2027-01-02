#pragma once

#include <array>
#include <cmath>
#include <cstddef>
#include <ostream>
#include <type_traits>
#include <utility>

namespace math {

template <typename T>
concept NumericType = std::is_arithmetic_v<T>;

namespace detail {

// Arithmetic type for T op U: applies integer promotion and is always signed.
template <typename T, typename U>
struct result {
  using C = decltype(std::declval<T>() + std::declval<U>());
  using type =
      std::conditional_t<std::is_floating_point_v<C>, std::type_identity<C>,
                         std::make_signed<C>>::type;
};

template <typename T, typename U>
using result_t = result<T, U>::type;

}  // namespace detail

template <NumericType T, std::size_t N>
class vec {
 private:
  static_assert(std::is_signed_v<T>, "vec: vec should be of signed type");

 public:
  [[nodiscard]] static constexpr std::size_t dim() noexcept { return N; }

  [[nodiscard]] constexpr T& operator[](std::size_t index) noexcept {
    return data[index];
  }

  [[nodiscard]] constexpr const T& operator[](
      std::size_t index) const noexcept {
    return data[index];
  }

  template <NumericType U>
  constexpr auto& operator+=(const vec<U, N>& other) {
    for (std::size_t i = 0; i < N; ++i) {
      data[i] = static_cast<T>(static_cast<detail::result_t<T, U>>(data[i]) +
                               static_cast<detail::result_t<T, U>>(other[i]));
    }
    return *this;
  }

  template <NumericType U>
  constexpr auto& operator-=(const vec<U, N>& other) {
    for (std::size_t i = 0; i < N; ++i) {
      data[i] = static_cast<T>(static_cast<detail::result_t<T, U>>(data[i]) -
                               static_cast<detail::result_t<T, U>>(other[i]));
    }
    return *this;
  }

  template <NumericType U>
  constexpr auto& operator*=(const U scalar) {
    for (std::size_t i = 0; i < N; ++i) {
      data[i] = static_cast<T>(static_cast<detail::result_t<T, U>>(data[i]) *
                               static_cast<detail::result_t<T, U>>(scalar));
    }
    return *this;
  }

  template <NumericType U>
  constexpr auto& operator*=(const vec<U, N>& other) {
    for (std::size_t i = 0; i < N; ++i) {
      data[i] = static_cast<T>(static_cast<detail::result_t<T, U>>(data[i]) *
                               static_cast<detail::result_t<T, U>>(other[i]));
    }
    return *this;
  }

  template <NumericType U>
  constexpr auto& operator/=(const U scalar) {
    for (std::size_t i = 0; i < N; ++i) {
      data[i] = static_cast<T>(static_cast<detail::result_t<T, U>>(data[i]) /
                               static_cast<detail::result_t<T, U>>(scalar));
    }
    return *this;
  }

  template <NumericType U>
  [[nodiscard]] constexpr auto operator+(const vec<U, N>& other) const {
    using R = detail::result_t<T, U>;
    vec<R, N> result{*this};
    result += other;
    return result;
  }

  template <NumericType U>
  [[nodiscard]] constexpr auto operator*(const U scalar) const {
    using R = detail::result_t<T, U>;
    vec<R, N> result{*this};
    result *= scalar;
    return result;
  }

  [[nodiscard]] constexpr auto operator-() const {
    vec result{};
    for (std::size_t i = 0; i < N; ++i) result[i] = -data[i];
    return result;
  }

  template <NumericType U>
  [[nodiscard]] constexpr auto operator-(const vec<U, N>& other) const {
    using R = detail::result_t<T, U>;
    vec<R, N> result{*this};
    result -= other;
    return result;
  }

  template <NumericType U>
  [[nodiscard]] constexpr auto operator/(const U scalar) const {
    using R = detail::result_t<T, U>;
    vec<R, N> result{*this};
    result /= scalar;
    return result;
  }

  template <NumericType U>
  [[nodiscard]] constexpr auto operator*(const vec<U, N>& other) const {
    using R = detail::result_t<T, U>;
    vec<R, N> result{*this};
    result *= other;
    return result;
  }

  template <NumericType U>
  [[nodiscard]] constexpr auto dot(const vec<U, N>& other) const {
    using R = detail::result_t<T, U>;
    R result{};

    for (std::size_t i = 0; i < N; ++i) {
      result += static_cast<R>(data[i]) * static_cast<R>(other[i]);
    }

    return result;
  }

  [[nodiscard]] constexpr auto norm_sq() const { return dot(*this); }

  [[nodiscard]] auto norm() const { return std::sqrt(norm_sq()); }

  template <NumericType U>
  [[nodiscard]] constexpr auto dis_sq(const vec<U, N>& other) const {
    return (*this - other).norm_sq();
  }

  template <NumericType U>
  [[nodiscard]] auto dis(const vec<U, N>& other) const {
    return std::sqrt(dis_sq(other));
  }

  [[nodiscard]] auto unit() const {
    auto len = norm();
    return len == 0 ? vec<decltype(len), N>{} : (*this / len);
  }

  template <NumericType U>
  [[nodiscard]] friend constexpr auto operator*(const U scalar, const vec& v) {
    return v * scalar;
  }

  friend auto& operator<<(std::ostream& os, const vec& v) {
    os << '<';
    for (std::size_t i = 0; i < N; ++i) {
      if (i != 0) os << ", ";
      os << +v[i];
    }
    os << '>';
    return os;
  }

  [[nodiscard]] friend constexpr bool operator==(const vec&,
                                                 const vec&) = default;

  constexpr vec() = default;

  template <NumericType... Args>
    requires(sizeof...(Args) == N)
  constexpr explicit(N == 1) vec(Args... args)
      : data{static_cast<T>(args)...} {}

  template <NumericType U>
  constexpr explicit vec(const vec<U, N>& other) {
    for (std::size_t i = 0; i < N; ++i) data[i] = static_cast<T>(other[i]);
  }

  [[nodiscard]] constexpr T& x() noexcept
    requires(N >= 1)
  {
    return data[0];
  }
  [[nodiscard]] constexpr const T& x() const noexcept
    requires(N >= 1)
  {
    return data[0];
  }

  [[nodiscard]] constexpr T& y() noexcept
    requires(N >= 2)
  {
    return data[1];
  }
  [[nodiscard]] constexpr const T& y() const noexcept
    requires(N >= 2)
  {
    return data[1];
  }

  [[nodiscard]] constexpr T& z() noexcept
    requires(N >= 3)
  {
    return data[2];
  }
  [[nodiscard]] constexpr const T& z() const noexcept
    requires(N >= 3)
  {
    return data[2];
  }

  constexpr void to_zeros() noexcept {
    for (std::size_t i = 0; i < N; ++i) data[i] = 0;
  }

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

}  // namespace math
