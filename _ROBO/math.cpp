#include "math.h"

namespace ROBO_math
{
	double determinant(const matrix& M)
	{
		if ((0 == M.rows() && 0 == M.columns()) || (M.rows() != M.columns()))
		{
			return 0.0;
		}
		if (1 == M.rows() && 1 == M.columns())
		{
			return M.at(0, 0);
		}
		if (2 == M.rows() && 2 == M.columns())
		{
			return
				M.at(0, 0) * M.at(1, 1) -
				M.at(1, 0) * M.at(0, 1);
		}
		if (3 == M.rows() && 3 == M.columns())
		{
			return 
				M.at(0, 0) * M.at(1, 1) * M.at(2, 2) + 
				M.at(0, 1) * M.at(1, 2) * M.at(2, 0) + 
				M.at(0, 2) * M.at(1, 0) * M.at(2, 1) -
				M.at(0, 2) * M.at(1, 1) * M.at(2, 0) -
				M.at(0, 1) * M.at(1, 0) * M.at(2, 2) -
				M.at(0, 0) * M.at(1, 2) * M.at(2, 1);
		}
		matrix A(M.rows() - 1, M.columns() - 1);
		double d = 0.0;
		for (int c = 0; c < M.columns(); ++c)
		{
			for (int r = 1; r < M.rows(); ++r)
			{
				unsigned int k = 0;
				for (int j = 0; j < M.columns(); ++j)
				{
					if (j != c)
					{
						A.set(r - 1, k, M.at(r, j));
						++k;
					}
				}
			}
			d += M.at(0, c) * determinant(A) * (c % 2 != 0 ? -1 : 1);
		}
		return d;
	}
	matrix inverse(const matrix& M)
	{
		if ((0 == M.rows() && 0 == M.columns()) || (M.rows() != M.columns()))
		{
			return matrix();
		}
		const double d = determinant(M);
		if (0.0 == d || !std::isfinite(d))
		{
			return matrix();
		}
		if (1 == M.rows() && 1 == M.columns())
		{
			matrix A(1, 1);
			A.set(0, 0, 1.0 / d);
			return A;
		}
		matrix A(M.rows(), M.columns());
		if (2 == M.rows() && 2 == M.columns())
		{
			A.set(0, 0, M.at(1, 1));
			A.set(0, 1, -M.at(0, 1));
			A.set(1, 0, -M.at(1, 0));
			A.set(1, 1, M.at(0, 0));
			return A / d;
		}
		for (unsigned int i = 0; i < M.rows(); ++i)
		{
			for (unsigned int j = 0; j < M.columns(); ++j)
			{
				matrix B(M.rows() - 1, M.columns() - 1);
				unsigned int k = 0;
				for (unsigned int i1 = 0; i1 < M.rows(); ++i1)
				{
					if (i1 != i)
					{
						unsigned int l = 0;
						for (unsigned int j1 = 0; j1 < M.columns(); ++j1)
						{
							if (j1 != j)
							{
								B.set(k, l, M.at(i1, j1));
								++l;
							}
						}
						++k;
					}
				}
				A.set(i, j, determinant(B) * ((i + j) % 2 == 0 ? 1 : -1));
			}
		}
		return A.transposed() / d;
	}
}
