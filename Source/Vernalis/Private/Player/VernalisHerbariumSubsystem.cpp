#include "Player/VernalisHerbariumSubsystem.h"

#include "Plants/VernalisPlantSpecies.h"

bool UVernalisHerbariumSubsystem::RecordSpecies(UVernalisPlantSpecies* Species)
{
	if (!Species || Recorded.Contains(Species))
	{
		return false;
	}

	Recorded.Add(Species);
	OnSpeciesRecorded.Broadcast(Species);
	return true;
}
