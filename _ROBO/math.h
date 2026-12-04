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
			float x_{0.0};
			float y_{0.0};
			float z_{0.0};
		public:
			vector() {}
			vector(const float x, const float y, const float z)
			{
				x_ = x;
				y_ = y;
				z_ = z;
			}
			vector(const vector& v)
			{
				x_ = v.x_;
				y_ = v.y_;
				z_ = v.z_;
			}
			const vector& operator=(const vector& v)
			{
				x_ = v.x_;
				y_ = v.y_;
				z_ = v.z_;
				return *this;
			}
			const vector& operator+=(const vector& v)
			{
				x_ += v.x_;
				y_ += v.y_;
				z_ += v.z_;
				return *this;
			}
			const vector& operator-=(const vector& v)
			{
				x_ -= v.x_;
				y_ -= v.y_;
				z_ -= v.z_;
				return *this;
			}
			const vector& operator*=(const vector& v)
			{
				x_ *= v.x_;
				y_ *= v.y_;
				z_ *= v.z_;
				return *this;
			}
			const vector& operator*=(const float scalar)
			{
				x_ *= scalar;
				y_ *= scalar;
				z_ *= scalar;
				return *this;
			}
			const vector& operator/=(const float scalar)
			{
				x_ /= scalar;
				y_ /= scalar;
				z_ /= scalar;
				return *this;
			}
			vector operator+(const vector& v) const
			{
				return vector(x_ + v.x_, y_ + v.y_, z_ + v.z_);
			}
			vector operator-(const vector& v) const
			{
				return vector(x_ - v.x_, y_ - v.y_, z_ - v.z_);
			}
			vector operator-() const
			{
				return vector(-x_, -y_, -z_);
			}
			vector normalized() const
			{
				float l = *this;
				return 0 == l ? vector(0.0, 0.0, 0.0) : vector(x_ / l, y_ / l, z_ / l);
			}
			vector operator*(const float scalar) const
			{
				return vector(x_ * scalar, y_ * scalar, z_ * scalar);
			}
			vector operator*(const vector& v) const
			{
				return vector(x_ * v.x_, y_ * v.y_, z_ * v.z_);
			}
			vector operator/(const float scalar) const
			{
				return vector(x_ / scalar, y_ / scalar, z_ / scalar);
			}
			float scalar_product(const vector& v) const
			{
				return x_ * v.x_ + y_ * v.y_ + z_ * v.z_;
			}
			vector vector_product(const vector& v) const
			{
				return vector(y_ * v.z_ - z_ * v.y_, z_ * v.x_ - x_ * v.z_, x_ * v.y_ - y_ * v.x_);
			}
			operator float() const
			{
				return std::sqrt(x_ * x_ + y_ * y_ + z_ * z_);
			}
			inline float x() const
			{
				return x_;
			}
			inline float y() const
			{
				return y_;
			}
			inline float z() const
			{
				return z_;
			}
			inline bool is_null() const
			{
				return x_ == 0.0 && y_ == 0.0 && z_ == 0.0;
			}
			void log(const std::string& name)
			{
				ESP_LOGI(TAG, "%s: %06.3f %06.3f %06.3f", name.c_str(), x_, y_, z_);
			}
			const vector& swap_xy()
			{
				float s = x_;
				x_ = y_;
				y_ = s;
				return *this;
			}
	};
	class quaternion
	{
		private:
			float w_{0.0};
			vector v_;
		public:
			quaternion() {}
			quaternion(const float w, const vector& v)
			{
				w_ = w;
				v_ = v;
			}
			const quaternion& operator=(const quaternion& q)
			{
				w_ = q.w_;
				v_ = q.v_;
				return *this;
			}
			quaternion operator*(const quaternion& q) const
			{
				return
					quaternion(
							w_ * q.w_ - v_.x() * q.v_.x() - v_.y() * q.v_.y() - v_.z() * q.v_.z(),
							vector(
								w_ * q.v_.x() + v_.x() * q.w_ + v_.y() * q.v_.z() - v_.z() * q.v_.y(),
								w_ * q.v_.y() - v_.x() * q.v_.z() + v_.y() * q.w_ + v_.z() * q.v_.x(),
								w_ * q.v_.z() + v_.x() * q.v_.y() - v_.y() * q.v_.x() + v_.z() * q.w_
								)
							);
			}
			quaternion operator*(const vector& v) const
			{
				return *this * quaternion(0, v);
			}
			quaternion operator-() const
			{
				return quaternion(w_, -v_);
			}
			operator vector() const
			{
				return v_;
			}
			inline float w() const
			{
				return w_;
			}
	};
	class matrix
	{
		private:
			static constexpr auto TAG = "ROBO_math::matrix";
			unsigned int rows_;
			unsigned int columns_;
			double* v_;
		public:
			matrix()
			{
				rows_ = 0;
				columns_ = 0;
				v_ = nullptr;
			}
			matrix(const unsigned int rows, const unsigned int columns):
				rows_(rows),
				columns_(columns)
			{
				if (rows_ != 0 && columns_ != 0)
				{
					v_ = new double[rows_ * columns_];
					memset(v_, 0, sizeof(double) * rows_ * columns_);
				}
				else
				{
					rows_ = 0;
					columns_ = 0;
					v_ = nullptr;
				}
			}
			matrix(const matrix& M)
			{
				rows_ = M.rows_;
				columns_ = M.columns_;
				v_ = nullptr;
				if (rows_ + columns_ != 0)
				{
					v_ = new double[rows_ * columns_];
					memcpy(v_, M.v_, sizeof(double) * rows_ * columns_);
				}
			}
			const matrix& operator=(const matrix& M)
			{
				if (v_)
				{
					delete[] v_;
				}
				rows_ = M.rows_;
				columns_ = M.columns_;
				if (rows_ + columns_ != 0)
				{
					v_ = new double[rows_ * columns_];
					for (unsigned int i = 0; i < rows_ * columns_; ++i)
					{
						v_[i] = M.v_[i];
					}
				}
				else
				{
					v_ = nullptr;
				}
				return *this;
			}
			matrix operator*(const double scalar)
			{
				matrix A(*this);
				for (unsigned int i = 0; i < rows_; ++i)
				{
					for (unsigned int j = 0; j < columns_; ++j)
					{
						A.set(i, j, at(i, j) * scalar);
					}
				}
				return A;
			}
			matrix operator/(const double scalar)
			{
				matrix A(*this);
				for (unsigned int i = 0; i < rows_; ++i)
				{
					for (unsigned int j = 0; j < columns_; ++j)
					{
						A.set(i, j, at(i, j) / scalar);
					}
				}
				return A;
			}
			matrix operator*(const matrix& M) const
			{
				if (columns_ == M.rows_)
				{
					matrix A(rows_, M.columns_);
					for (unsigned int i = 0; i < rows_; ++i)
					{
						for (unsigned int j = 0; j < M.columns_; ++j)
						{
							double scalar_product = 0;
							for (unsigned int k = 0; k < columns_; ++k)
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
				if (row >= rows_ || column >= columns_)
				{
					return 0.0;
				}
				return v_[row * columns_ + column];
			}
			inline void set(const unsigned int row, const unsigned int column, const double value)
			{
				if (row >= rows_ || column >= columns_)
				{
					return;
				}
				v_[row * columns_ + column] = value;
			}
			matrix transposed() const
			{
				matrix M(columns_, rows_);
				for (unsigned int i = 0; i < rows_; ++i)
				{
					for (unsigned int j = 0; j < columns_; ++j)
					{
						M.set(j, i, at(i, j));
					}
				}
				return M;
			}
			inline unsigned int rows() const
			{
				return rows_;
			}
			inline unsigned int columns() const
			{
				return columns_;
			}
			void log(const std::string& name)
			{
				ESP_LOGI(TAG, "%s: %d %d", name.c_str(), rows_, columns_);
				for (unsigned int i = 0; i < rows_; ++i)
				{
					std::string row;
					for (unsigned int j = 0; j < columns_; ++j)
					{
						row += std::format(" {:010.4f}", at(i, j));
					}
					ESP_LOGI(TAG, "%s", row.c_str());
				}
			}
			~matrix()
			{
				delete[] v_;
			}
	};
	double determinant(const matrix& M);
	matrix inverse(const matrix& M);
}
