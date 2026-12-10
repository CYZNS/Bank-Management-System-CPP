#include<iostream>
using namespace std;
template<class T>
class calculator
{
private:
	T number1, number2;

	
public:
	calculator(T n1, T n2)
	{
		number1 = n1;
		number2 = n2;
	}
	void print()
	{
		cout << add() << endl << endl;
		cout << subtract() << endl << endl;
		cout << mulitply() << endl << endl;
	}
	T add()
	{
		return number1 + number2;
	}
	T subtract()
	{
		return number1 - number2;
	}
	T mulitply()
	{
		return number1 * number2;
	}
	
};

int main()
{
	calculator<float>calc1(20.5, 0.5);
	calc1.print();
	calculator<int>calc2(10, 20);
	calc2.print();

}