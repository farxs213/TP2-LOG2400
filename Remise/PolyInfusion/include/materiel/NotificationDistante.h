#pragma once
#include "ObservateurReserve.h"

class NotificationDistante : public ObservateurReserve
{
public:

    void notifier(const std::string& message) override;

};
