#include <iostream>
#include <materiel/NotificationDistante.h>

void NotificationDistante::notifier(const std::string& message)
{
	std::cout<<"[Notification distante] "<<message<<std::endl;
}
