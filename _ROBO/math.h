#pragma once

#include <cmath>
#include <cstring>
#include <string>
#include <format>
#include <esp_log.h>

namespace ROBO_math
{
	static constexpr auto __TAG = "ROBO_math";
	static constexpr float __degrees_to_radians = M_PI / 180.0;
	class vector
	{
		private:
			static constexpr auto __TAG = "ROBO_math";
			float _x = {0.0};
			float _y = {0.0};
			float _z = {0.0};
		public:
			vector() {}
			vector(const float x, const float y, const float z)
			{
				_x = x;
				_y = y;
				_z = z;
			}
			vector(const vector& v)
			{
				_x = v._x;
				_y = v._y;
				_z = v._z;
			}
			const vector& operator=(const vector& v)
			{
				_x = v._x;
				_y = v._y;
				_z = v._z;
				return *this;
			}
			const vector& operator+=(const vector& v)
			{
				_x += v._x;
				_y += v._y;
				_z += v._z;
				return *this;
			}
			const vector& operator-=(const vector& v)
			{
				_x -= v._x;
				_y -= v._y;
				_z -= v._z;
				return *this;
			}
			const vector& operator*=(const vector& v)
			{
				_x *= v._x;
				_y *= v._y;
				_z *= v._z;
				return *this;
			}
			const vector& operator*=(const float scalar)
			{
				_x *= scalar;
				_y *= scalar;
				_z *= scalar;
				return *this;
			}
			const vector& operator/=(const float scalar)
			{
				_x /= scalar;
				_y /= scalar;
				_z /= scalar;
				return *this;
			}
			const vector operator+(const vector& v) const
			{
				return vector(_x + v._x, _y + v._y, _z + v._z);
			}
			const vector operator-(const vector& v) const
			{
				return vector(_x - v._x, _y - v._y, _z - v._z);
			}
			const vector operator-() const
			{
				return vector(-_x, -_y, -_z);
			}
			const vector normalized() const
			{
				float l = *this;
				return 0 == l ? vector(0.0, 0.0, 0.0) : vector(_x / l, _y / l, _z / l);
			}
			const vector operator*(const float scalar) const
			{
				return vector(_x * scalar, _y * scalar, _z * scalar);
			}
			const vector operator*(const vector& v) const
			{
				return vector(_x * v._x, _y * v._y, _z * v._z);
			}
			const vector operator/(const float scalar) const
			{
				return vector(_x / scalar, _y / scalar, _z / scalar);
			}
			float scalar_product(const vector& v) const
			{
				return _x * v._x + _y * v._y + _z * v._z;
			}
			const vector vector_product(const vector& v) const
			{
				return vector(_y * v._z - _z * v._y, _z * v._x - _x * v._z, _x * v._y - _y * v._x);
			}
			operator float() const
			{
				return std::sqrt(_x * _x + _y * _y + _z * _z);
			}
			inline float x() const
			{
				return _x;
			}
			inline float y() const
			{
				return _y;
			}
			inline float z() const
			{
				return _z;
			}
			inline bool is_null() const
			{
				return _x == 0.0 && _y == 0.0 && _z == 0.0;
			}
			void log(const std::string& name)
			{
				ESP_LOGI(__TAG, "%s: %06.3f %06.3f %06.3f", name.c_str(), _x, _y, _z);
			}
			const vector& swap_xy()
			{
				float s = _x;
				_x = _y;
				_y = s;
				return *this;
			}
	};
	class quaternion
	{
		private:
			float _w = {0.0};
			vector _v;
		public:
			quaternion() {}
			quaternion(const float w, const vector& v)
			{
				_w = w;
				_v = v;
			}
			const quaternion& operator=(const quaternion& q)
			{
				_w = q._w;
				_v = q._v;
				return *this;
			}
			const quaternion operator*(const quaternion& q) const
			{
				return
					quaternion(
							_w * q._w - _v.x() * q._v.x() - _v.y() * q._v.y() - _v.z() * q._v.z(),
							vector(
								_w * q._v.x() + _v.x() * q._w + _v.y() * q._v.z() - _v.z() * q._v.y(),
								_w * q._v.y() - _v.x() * q._v.z() + _v.y() * q._w + _v.z() * q._v.x(),
								_w * q._v.z() + _v.x() * q._v.y() - _v.y() * q._v.x() + _v.z() * q._w 
								)
							);
			}
			const quaternion operator*(const vector& v) const
			{
				return *this * quaternion(0, v);
			}
			const quaternion operator-() const
			{
				return quaternion(_w, -_v);
			}
			operator vector() const
			{
				return _v;
			}
			inline float w() const
			{
				return _w;
			}
	};
	class matrix
	{
		private:
			static constexpr auto __TAG = "ROBO_math::matrix";
			unsigned int _rows;
			unsigned int _columns;
			double* _v;
		public:
			matrix()
			{
				_rows = 0;
				_columns = 0;
				_v = nullptr;
			}
			matrix(const unsigned int rows, const unsigned int columns):
				_rows(rows),
				_columns(columns)
			{
				if (_rows != 0 && _columns != 0)
				{
					_v = new double[_rows * _columns];
					memset(_v, 0, sizeof(double) * _rows * _columns);
				}
				else
				{
					_rows = 0;
					_columns = 0;
					_v = nullptr;
				}
			}
			matrix(const matrix& M)
			{
				_rows = M._rows;
				_columns = M._columns;
				_v = nullptr;
				if (_rows + _columns != 0)
				{
					_v = new double[_rows * _columns];
					memcpy(_v, M._v, sizeof(double) * _rows * _columns);
				}
			}
			const matrix& operator=(const matrix& M)
			{
				if (_v)
				{
					delete[] _v;
				}
				_rows = M._rows;
				_columns = M._columns;
				if (_rows + _columns != 0)
				{
					_v = new double[_rows * _columns];
					for (unsigned int i = 0; i < _rows * _columns; ++i)
					{
						_v[i] = M._v[i];
					}
				}
				else
				{
					_v = nullptr;
				}
				return *this;
			}
			matrix operator*(const double scalar)
			{
				matrix A(*this);
				for (unsigned int i = 0; i < _rows; ++i)
				{
					for (unsigned int j = 0; j < _columns; ++j)
					{
						A.set(i, j, at(i, j) * scalar);
					}
				}
				return A;
			}
			matrix operator/(const double scalar)
			{
				matrix A(*this);
				for (unsigned int i = 0; i < _rows; ++i)
				{
					for (unsigned int j = 0; j < _columns; ++j)
					{
						A.set(i, j, at(i, j) / scalar);
					}
				}
				return A;
			}
			matrix operator*(const matrix& M) const
			{
				if (_columns == M._rows)
				{
					matrix A(_rows, M._columns);
					for (unsigned int i = 0; i < _rows; ++i)
					{
						for (unsigned int j = 0; j < M._columns; ++j)
						{
							double scalar_product = 0;
							for (unsigned int k = 0; k < _columns; ++k)
							{
								scalar_product += at(i, k) * M.at(k, j);
							}
							A.set(i, j, scalar_product);
						}
					}
					return A;
				}
				return matrix();
			}
			inline double at(const unsigned int row, const unsigned int column) const
			{
				if (row >= _rows || column >= _columns)
				{
					return 0.0;
				}
				return _v[row * _columns + column];
			}
			inline void set(const unsigned int row, const unsigned int column, const double value)
			{
				if (row >= _rows || column >= _columns)
				{
					return;
				}
				_v[row * _columns + column] = value;
			}
			matrix transposed() const
			{
				matrix M(_columns, _rows);
				for (unsigned int i = 0; i < _rows; ++i)
				{
					for (unsigned int j = 0; j < _columns; ++j)
					{
						M.set(j, i, at(i, j));
					}
				}
				return M;
			}
			inline unsigned int rows() const
			{
				return _rows;
			}
			inline unsigned int columns() const
			{
				return _columns;
			}
			void log(const std::string& name)
			{
				ESP_LOGI(__TAG, "%s: %d %d", name.c_str(), _rows, _columns);
				for (unsigned int i = 0; i < _rows; ++i)
				{
					std::string row;
					for (unsigned int j = 0; j < _columns; ++j)
					{
						row += std::format(" {:010.4f}", at(i, j));
					}
					ESP_LOGI(__TAG, "%s", row.c_str());
				}
			}
			~matrix()
			{
				delete[] _v;
			}
	};
	double determinant(const matrix& M);
	matrix inverse(const matrix& M);
}
