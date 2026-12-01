#pragma once
#include "ObservateurReserve.h"

class NotificationEcran : public ObservateurReserve
{
public:

    void notifier(const std::string& message) override;

};
