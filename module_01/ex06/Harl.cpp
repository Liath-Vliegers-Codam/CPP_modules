
#include "./Harl.hpp"

void Harl::debug()
{
	std::cout << "[ DEBUG ]" << std::endl;
	std::cout
		<< "I love having extra jalapenos for my 7XL-double-cheese-triple-pickle-special-ketchup burger. I really do!"
		<< std::endl;
}
void Harl::info()
{
	std::cout << "[ INFO ]" << std::endl;
	std::cout << "I cannot believe adding extra jalapenos costs more money. You didn’t put enough jalapenos in my "
				 "burger! If you did, I wouldn’t be asking for more!"
			  << std::endl;
}
void Harl::warning()
{
	std::cout << "[ WARNING ]" << std::endl;
	std::cout << "I think I deserve to have some extra jalapenos for free. I’ve been coming for years, whereas you "
				 "started working here just last month."
			  << std::endl;
}
void Harl::error()
{
	std::cout << "[ ERROR ]" << std::endl;
	std::cout << "This is unacceptable! I want to speak to the manager now." << std::endl;
}

void Harl::complain(int level)
{
	switch (level)
	{
		case 0:
			Harl::debug();
			// fall through
		case 1:
			Harl::info();
			// fall through
		case 2:
			Harl::warning();
			// fall through
		case 3:
			Harl::error();
			break;
		default:
			std::cout << "[ Probably complaining about insignificant problems ]" << std::endl;
			break;
	}
}
