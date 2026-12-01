#pragma once
#include "DistributeurEau.h"
#include "DistributeurThe.h"
#include "SystemeChauffage.h"
#include <memory>
class FabriqueMachine
{

public:
	virtual std::unique_ptr<DistributeurEau> creerDistributeurEau()=0;
	virtual std::unique_ptr<DistributeurThe> creerDistributeurThe()=0;
	virtual std::unique_ptr<SystemeChauffage> creerSystemeChauffage() = 0;
	virtual ~FabriqueMachine() = default;

};
