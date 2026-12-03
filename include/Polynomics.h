

#ifndef MY_POLYNOMICS_H
#define MY_POLYNOMICS_H

#include "List.h"

struct Monome
{
	double coef;
	unsigned short deg;
};

class MyPolynomics
{
private:
	TForwardList<Monome> poly;

public:
	MyPolynomics();
	void addMonome(double coef, unsigned short deg);
	MyPolynomics operator+(const MyPolynomics& other) const;
	MyPolynomics operator*(const MyPolynomics& other) const;

	double calculate(double x) const;

};


MyPolynomics::MyPolynomics()
{
	poly.Push_Back({ 0.0, 0 });
}


void MyPolynomics::addMonome(double coef, unsigned short deg)
{
	if (deg > 999)
		throw invalid_argument("Invalid degree: must be <= 999");
	if (coef == 0.0)
		return;

	int index = 0;
	for (auto it = poly.begin(); it != poly.end(); ++it, ++index)
	{
		if (it.IsLast())
			break;

		if (it->deg == deg)
		{
			it->coef += coef;
			if (it->coef == 0.0)
				poly.RemoveAt(index);
			return;
		}

		if (it->deg < deg)
			break;
	}
	poly.InsertAt(index, { coef, deg });
}


MyPolynomics MyPolynomics::operator+(const MyPolynomics& other) const
{
	MyPolynomics res;
	res.poly.Clear();
	res.poly.Push_Back({ 0.0, 0 });

	auto x = poly.begin();
	auto y = other.poly.begin();

	while (!x.IsLast() || !y.IsLast())
	{
		if (x.IsLast())
		{
			res.poly.InsertAt(res.poly.Size() - 1, *y);
			++y;
		}

		else if (y.IsLast())
		{
			res.poly.InsertAt(res.poly.Size() - 1, *x);
			++x;
		}

		else if (x->deg == y->deg)
		{
			double sum = x->coef + y->coef;
			if (sum != 0.0)
				res.poly.InsertAt(res.poly.Size() - 1, { sum, x->deg });
			++x;
			++y;
		}

		else if (x->deg > y->deg)
		{
			res.poly.InsertAt(res.poly.Size() - 1, *x);
			++x;
		}

		else
		{
			res.poly.InsertAt(res.poly.Size() - 1, *y);
			++y;
		}
	}

	return res;
}


MyPolynomics MyPolynomics::operator*(const MyPolynomics& other) const
{
	MyPolynomics res;

	for (auto x = poly.begin(); !x.IsLast(); ++x)
	{
		MyPolynomics tmp;
		for (auto y = other.poly.begin(); !y.IsLast(); ++y)
		{
			double newCoef = x->coef * y->coef;
			unsigned short newDeg = x->deg + y->deg;
			if (newDeg > 999)
				throw overflow_error("Degree > 999");
			tmp.addMonome(newCoef, newDeg);
		}
		res = res + tmp;
	}

	return res;
}


double MyPolynomics::calculate(double x) const
{
	double sum = 0.0;
	for (auto it = poly.begin(); !it.IsLast(); ++it)
		sum += it->coef * pow(x, it->deg);

	return sum;
}

#endif
