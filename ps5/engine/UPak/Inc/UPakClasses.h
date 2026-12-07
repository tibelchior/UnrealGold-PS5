/*=============================================================================
	UPakClasses.h: native classes of Return to Na Pali (UPak.u).

	The originals are compiled into the Windows UPak.dll. This is a new
	implementation written from the declarations in UPak.u and from how the
	Predator script calls them. Members must match the script's, in order.
=============================================================================*/

#include "Engine.h"

#pragma pack (push,4) /* Match UnrealScript native class mirror layout */

class APathNodeIterator : public AActor
{
public:
	enum { MAX_PATH_NODES = 64 };

	// Script members.
	ANavigationPoint*	NodePath[MAX_PATH_NODES];
	INT					NodeCount;
	INT					NodeIndex;
	INT					NodeCost;
	FVector				NodeStart;

	DECLARE_CLASS(APathNodeIterator,AActor,CLASS_Transient)
	NO_DEFAULT_CONSTRUCTOR(APathNodeIterator)

	// Fills NodePath with the cheapest route from the node nearest Start to the node nearest End.
	void BuildPath( FVector Start, FVector End );
	// Moves to an entry of the route and returns it; NULL, without moving, if there is no such entry.
	ANavigationPoint* MoveTo( INT Index );
	// The pawn the route has to suit, or NULL for any.
	virtual APawn* GetTraveller() { return NULL; }

	DECLARE_FUNCTION(execBuildPath);
	DECLARE_FUNCTION(execGetFirst);
	DECLARE_FUNCTION(execGetPrevious);
	DECLARE_FUNCTION(execGetCurrent);
	DECLARE_FUNCTION(execGetNext);
	DECLARE_FUNCTION(execGetLast);
	DECLARE_FUNCTION(execGetLastVisible);
};

class APawnPathNodeIterator : public APathNodeIterator
{
public:
	APawn*	Pawn;

	DECLARE_CLASS(APawnPathNodeIterator,APathNodeIterator,CLASS_Transient)
	NO_DEFAULT_CONSTRUCTOR(APawnPathNodeIterator)

	virtual APawn* GetTraveller() { return Pawn; }

	DECLARE_FUNCTION(execSetPawn);
};

#pragma pack (pop)
