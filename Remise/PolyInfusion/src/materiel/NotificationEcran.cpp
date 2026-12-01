#include <iostream>
#include <materiel/NotificationEcran.h>

void NotificationEcran::notifier(const std::string& message)
{
	std::cout<<"[Écran] "<<message<<std::endl;
}
