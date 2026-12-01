#pragma once
#include "FabriqueMachine.h"

class FabriqueCompact : public FabriqueMachine
{
public:
	std::unique_ptr<DistributeurEau> creerDistributeurEau() override;
	std::unique_ptr<DistributeurThe> creerDistributeurThe() override;
	std::unique_ptr<SystemeChauffage> creerSystemeChauffage() override;
};
