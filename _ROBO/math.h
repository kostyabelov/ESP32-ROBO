#pragma once

#include <cmath>
#include <cstring>
#include <string>
#include <format>
#include <esp_log.h>

namespace ROBO_math
{
	static constexpr auto TAG = "ROBO_math";
	static constexpr float DEGREES_TO_RADIANS = M_PI / 180.0;
	class vector
	{
		private:
			static constexpr auto TAG = "ROBO_math";
			float m_x{0.0};
			float m_y{0.0};
			float m_z{0.0};
		public:
			vector() {}
			vector(const float x, const float y, const float z)
			{
				m_x = x;
				m_y = y;
				m_z = z;
			}
			vector(const vector& v)
			{
				m_x = v.m_x;
				m_y = v.m_y;
				m_z = v.m_z;
			}
			const vector& operator=(const vector& v)
			{
				m_x = v.m_x;
				m_y = v.m_y;
				m_z = v.m_z;
				return *this;
			}
			const vector& operator+=(const vector& v)
			{
				m_x += v.m_x;
				m_y += v.m_y;
				m_z += v.m_z;
				return *this;
			}
			const vector& operator-=(const vector& v)
			{
				m_x -= v.m_x;
				m_y -= v.m_y;
				m_z -= v.m_z;
				return *this;
			}
			const vector& operator*=(const vector& v)
			{
				m_x *= v.m_x;
				m_y *= v.m_y;
				m_z *= v.m_z;
				return *this;
			}
			const vector& operator*=(const float scalar)
			{
				m_x *= scalar;
				m_y *= scalar;
				m_z *= scalar;
				return *this;
			}
			const vector& operator/=(const float scalar)
			{
				m_x /= scalar;
				m_y /= scalar;
				m_z /= scalar;
				return *this;
			}
			vector operator+(const vector& v) const
			{
				return vector(m_x + v.m_x, m_y + v.m_y, m_z + v.m_z);
			}
			vector operator-(const vector& v) const
			{
				return vector(m_x - v.m_x, m_y - v.m_y, m_z - v.m_z);
			}
			vector operator-() const
			{
				return vector(-m_x, -m_y, -m_z);
			}
			vector normalized() const
			{
				float l = *this;
				return 0 == l ? vector(0.0, 0.0, 0.0) : vector(m_x / l, m_y / l, m_z / l);
			}
			vector operator*(const float scalar) const
			{
				return vector(m_x * scalar, m_y * scalar, m_z * scalar);
			}
			vector operator*(const vector& v) const
			{
				return vector(m_x * v.m_x, m_y * v.m_y, m_z * v.m_z);
			}
			vector operator/(const float scalar) const
			{
				return vector(m_x / scalar, m_y / scalar, m_z / scalar);
			}
			float scalar_product(const vector& v) const
			{
				return m_x * v.m_x + m_y * v.m_y + m_z * v.m_z;
			}
			vector vector_product(const vector& v) const
			{
				return vector(m_y * v.m_z - m_z * v.m_y, m_z * v.m_x - m_x * v.m_z, m_x * v.m_y - m_y * v.m_x);
			}
			operator float() const
			{
				return std::sqrt(m_x * m_x + m_y * m_y + m_z * m_z);
			}
			inline float x() const
			{
				return m_x;
			}
			inline float y() const
			{
				return m_y;
			}
			inline float z() const
			{
				return m_z;
			}
			inline bool is_null() const
			{
				return m_x == 0.0 && m_y == 0.0 && m_z == 0.0;
			}
			void log(const std::string& name)
			{
				ESP_LOGI(TAG, "%s: %06.3f %06.3f %06.3f", name.c_str(), m_x, m_y, m_z);
			}
			const vector& swap_xy()
			{
				float s = m_x;
				m_x = m_y;
				m_y = s;
				return *this;
			}
	};
	class quaternion
	{
		private:
			float m_w{0.0};
			vector m_v;
		public:
			quaternion() {}
			quaternion(const float w, const vector& v)
			{
				m_w = w;
				m_v = v;
			}
			const quaternion& operator=(const quaternion& q)
			{
				m_w = q.m_w;
				m_v = q.m_v;
				return *this;
			}
			quaternion operator*(const quaternion& q) const
			{
				return
					quaternion(
							m_w * q.m_w - m_v.x() * q.m_v.x() - m_v.y() * q.m_v.y() - m_v.z() * q.m_v.z(),
							vector(
								m_w * q.m_v.x() + m_v.x() * q.m_w + m_v.y() * q.m_v.z() - m_v.z() * q.m_v.y(),
								m_w * q.m_v.y() - m_v.x() * q.m_v.z() + m_v.y() * q.m_w + m_v.z() * q.m_v.x(),
								m_w * q.m_v.z() + m_v.x() * q.m_v.y() - m_v.y() * q.m_v.x() + m_v.z() * q.m_w
								)
							);
			}
			quaternion operator*(const vector& v) const
			{
				return *this * quaternion(0, v);
			}
			quaternion operator-() const
			{
				return quaternion(m_w, -m_v);
			}
			operator vector() const
			{
				return m_v;
			}
			inline float w() const
			{
				return m_w;
			}
	};
	class matrix
	{
		private:
			static constexpr auto TAG = "ROBO_math::matrix";
			unsigned int m_rows;
			unsigned int m_columns;
			double* m_v;
		public:
			matrix()
			{
				m_rows = 0;
				m_columns = 0;
				m_v = nullptr;
			}
			matrix(const unsigned int rows, const unsigned int columns):
				m_rows(rows),
				m_columns(columns)
			{
				if (m_rows != 0 && m_columns != 0)
				{
					m_v = new double[m_rows * m_columns];
					memset(m_v, 0, sizeof(double) * m_rows * m_columns);
				}
				else
				{
					m_rows = 0;
					m_columns = 0;
					m_v = nullptr;
				}
			}
			matrix(const matrix& M)
			{
				m_rows = M.m_rows;
				m_columns = M.m_columns;
				m_v = nullptr;
				if (m_rows + m_columns != 0)
				{
					m_v = new double[m_rows * m_columns];
					memcpy(m_v, M.m_v, sizeof(double) * m_rows * m_columns);
				}
			}
			const matrix& operator=(const matrix& M)
			{
				if (m_v)
				{
					delete[] m_v;
				}
				m_rows = M.m_rows;
				m_columns = M.m_columns;
				if (m_rows + m_columns != 0)
				{
					m_v = new double[m_rows * m_columns];
					for (unsigned int i = 0; i < m_rows * m_columns; ++i)
					{
						m_v[i] = M.m_v[i];
					}
				}
				else
				{
					m_v = nullptr;
				}
				return *this;
			}
			matrix operator*(const double scalar)
			{
				matrix A(*this);
				for (unsigned int i = 0; i < m_rows; ++i)
				{
					for (unsigned int j = 0; j < m_columns; ++j)
					{
						A.set(i, j, at(i, j) * scalar);
					}
				}
				return A;
			}
			matrix operator/(const double scalar)
			{
				matrix A(*this);
				for (unsigned int i = 0; i < m_rows; ++i)
				{
					for (unsigned int j = 0; j < m_columns; ++j)
					{
						A.set(i, j, at(i, j) / scalar);
					}
				}
				return A;
			}
			matrix operator*(const matrix& M) const
			{
				if (m_columns == M.m_rows)
				{
					matrix A(m_rows, M.m_columns);
					for (unsigned int i = 0; i < m_rows; ++i)
					{
						for (unsigned int j = 0; j < M.m_columns; ++j)
						{
							double scalar_product = 0;
							for (unsigned int k = 0; k < m_columns; ++k)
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
				if (row >= m_rows || column >= m_columns)
				{
					return 0.0;
				}
				return m_v[row * m_columns + column];
			}
			inline void set(const unsigned int row, const unsigned int column, const double value)
			{
				if (row >= m_rows || column >= m_columns)
				{
					return;
				}
				m_v[row * m_columns + column] = value;
			}
			matrix transposed() const
			{
				matrix M(m_columns, m_rows);
				for (unsigned int i = 0; i < m_rows; ++i)
				{
					for (unsigned int j = 0; j < m_columns; ++j)
					{
						M.set(j, i, at(i, j));
					}
				}
				return M;
			}
			inline unsigned int rows() const
			{
				return m_rows;
			}
			inline unsigned int columns() const
			{
				return m_columns;
			}
			void log(const std::string& name)
			{
				ESP_LOGI(TAG, "%s: %d %d", name.c_str(), m_rows, m_columns);
				for (unsigned int i = 0; i < m_rows; ++i)
				{
					std::string row;
					for (unsigned int j = 0; j < m_columns; ++j)
					{
						row += std::format(" {:010.4f}", at(i, j));
					}
					ESP_LOGI(TAG, "%s", row.c_str());
				}
			}
			~matrix()
			{
				delete[] m_v;
			}
	};
	double determinant(const matrix& M);
	matrix inverse(const matrix& M);
}
