#include<iostream>
#include<ctime>
int main()
{
	std::cout << "=== 欢迎来到猜数字游戏！===" << std::endl;
	std::cout << "我已经想好了一个1到99之间的数字，你能猜出来吗?" << std::endl;

	//初始化轮数，设置随机数字作为答案
	int number = 0;
	srand((unsigned int)time(NULL));
	int answer = rand() % 99 + 1;//生成1-100的随机数
	std::cout << "请输入你的猜测：";

	//设置循环流程
	while (1)
	{
		int input = 0;
		std::cin >> input;
		number++;

		if (input > answer)
		{
			std::cout << "猜测过大,再试试吧~" << std::endl;
		
		}
		else if (input <answer)
		{
			std::cout << "猜测过小，再试试吧~" << std::endl;
		
		}
		else
		{
			std::cout << "how lucky you are~" << std::endl;
			std::cout << "一共猜测了 "<<number<<"次~" << std::endl;
			break;
		}
	}

}