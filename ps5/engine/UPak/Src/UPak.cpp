/*=============================================================================
	UPak.cpp: path node iterators of Return to Na Pali.
=============================================================================*/

#include "UPakClasses.h"

IMPLEMENT_PACKAGE(UPak);
IMPLEMENT_CLASS(APathNodeIterator);
IMPLEMENT_CLASS(APawnPathNodeIterator);

// The nearest navigation point that can be seen from Location, or the nearest one if none can.
static ANavigationPoint* NearestNode( ULevel* Level, const FVector& Location )
{
	ANavigationPoint *Nearest = NULL, *Visible = NULL;
	FLOAT NearestDist = 0.f, VisibleDist = 0.f;
	for( ANavigationPoint* Node=Level->GetLevelInfo()->NavigationPointList; Node; Node=Node->nextNavigationPoint )
	{
		const FLOAT Dist = (Node->Location - Location).SizeSquared();
		if( !Nearest || Dist<NearestDist )
		{
			Nearest = Node;
			NearestDist = Dist;
		}
		if( (!Visible || Dist<VisibleDist) && Level->Model->FastLineCheck( Node->Location, Location ) )
		{
			Visible = Node;
			VisibleDist = Dist;
		}
	}
	return Visible ? Visible : Nearest;
}

void APathNodeIterator::BuildPath( FVector Start, FVector End )
{
	guard(APathNodeIterator::BuildPath);
	NodeCount = NodeIndex = NodeCost = 0;
	NodeStart = Start;
	for( INT i=0; i<MAX_PATH_NODES; i++ )
		NodePath[i] = NULL;

	ULevel* Level = GetLevel();
	if( !Level->GetLevelInfo()->NavigationPointList || !Level->ReachSpecs.Num() )
		return;
	ANavigationPoint* First = NearestNode( Level, Start );
	ANavigationPoint* Last  = NearestNode( Level, End );
	if( !First || !Last )
		return;

	APawn* Traveller = GetTraveller();

	// Dijkstra over the level's reach specs. Levels have a few hundred nodes at most.
	struct FEntry { ANavigationPoint* Node; INT Cost; INT From; UBOOL Done; };
	TArray<FEntry> Entries;
	TMap<ANavigationPoint*,INT> Lookup;
	{
		FEntry& E = Entries( Entries.Add() );
		E.Node = First; E.Cost = 0; E.From = INDEX_NONE; E.Done = 0;
		Lookup.Set( First, 0 );
	}
	INT Found = INDEX_NONE;
	for( ; ; )
	{
		INT Best = INDEX_NONE;
		for( INT i=0; i<Entries.Num(); i++ )
			if( !Entries(i).Done && (Best==INDEX_NONE || Entries(i).Cost<Entries(Best).Cost) )
				Best = i;
		if( Best==INDEX_NONE )
			break;
		Entries(Best).Done = 1;
		ANavigationPoint* Node = Entries(Best).Node;
		if( Node==Last )
		{
			Found = Best;
			break;
		}
		for( INT j=0; j<16 && Node->Paths[j]!=INDEX_NONE; j++ )
		{
			if( Node->Paths[j]<0 || Node->Paths[j]>=Level->ReachSpecs.Num() )
				continue;
			FReachSpec& Spec = Level->ReachSpecs( Node->Paths[j] );
			if( !Spec.End || !Spec.End->IsA(ANavigationPoint::StaticClass()) )
				continue;
			if( Traveller
				?	!Spec.supports( (INT)Traveller->CollisionRadius, (INT)Traveller->CollisionHeight, Traveller->calcMoveFlags() )
				:	(Spec.reachFlags & APawn::R_PLAYERONLY)!=0 )
				continue;
			ANavigationPoint* Next = (ANavigationPoint*)Spec.End;
			const INT Cost = Entries(Best).Cost + Max( Spec.distance, 0 ) + Max( Next->ExtraCost, 0 );
			INT* Known = Lookup.Find( Next );
			if( !Known )
			{
				const INT Index = Entries.Add();
				FEntry& E = Entries(Index);
				E.Node = Next; E.Cost = Cost; E.From = Best; E.Done = 0;
				Lookup.Set( Next, Index );
			}
			else if( !Entries(*Known).Done && Cost<Entries(*Known).Cost )
			{
				Entries(*Known).Cost = Cost;
				Entries(*Known).From = Best;
			}
		}
	}
	if( Found==INDEX_NONE )
		return;

	// Walk back from the end. A route longer than the array keeps its first entries.
	INT Length = 0;
	for( INT i=Found; i!=INDEX_NONE; i=Entries(i).From )
		Length++;
	INT Slot = Length;
	for( INT i=Found; i!=INDEX_NONE; i=Entries(i).From )
		if( --Slot<MAX_PATH_NODES )
			NodePath[Slot] = Entries(i).Node;
	NodeCount = Min<INT>( Length, MAX_PATH_NODES );
	NodeCost  = Entries(Found).Cost;
	unguard;
}

ANavigationPoint* APathNodeIterator::MoveTo( INT Index )
{
	if( Index<0 || Index>=NodeCount || Index>=MAX_PATH_NODES )
		return NULL;
	NodeIndex = Index;
	return NodePath[Index];
}

void APathNodeIterator::execBuildPath( FFrame& Stack, RESULT_DECL )
{
	guard(APathNodeIterator::execBuildPath);
	P_GET_VECTOR(Start);
	P_GET_VECTOR(End);
	P_FINISH;
	BuildPath( Start, End );
	unguardexec;
}

#define ITERATOR_STEP(name,index) \
	void APathNodeIterator::exec##name( FFrame& Stack, RESULT_DECL ) \
	{ \
		guard(APathNodeIterator::exec##name); \
		P_FINISH; \
		*(ANavigationPoint**)Result = MoveTo( index ); \
		unguardexec; \
	}
ITERATOR_STEP( GetFirst,    0 )
ITERATOR_STEP( GetPrevious, NodeIndex-1 )
ITERATOR_STEP( GetCurrent,  NodeIndex )
ITERATOR_STEP( GetNext,     NodeIndex+1 )
ITERATOR_STEP( GetLast,     NodeCount-1 )

// The farthest node of the route that can be seen from where the route starts.
void APathNodeIterator::execGetLastVisible( FFrame& Stack, RESULT_DECL )
{
	guard(APathNodeIterator::execGetLastVisible);
	P_FINISH;
	INT Index = Min<INT>( NodeCount, MAX_PATH_NODES )-1;
	while( Index>=0 && !(NodePath[Index] && GetLevel()->Model->FastLineCheck( NodePath[Index]->Location, NodeStart )) )
		Index--;
	*(ANavigationPoint**)Result = MoveTo( Index );
	unguardexec;
}

void APawnPathNodeIterator::execSetPawn( FFrame& Stack, RESULT_DECL )
{
	guard(APawnPathNodeIterator::execSetPawn);
	P_GET_OBJECT(APawn,InPawn);
	P_FINISH;
	Pawn = InPawn;
	unguardexec;
}

IMPLEMENT_FUNCTION( APathNodeIterator, INDEX_NONE, execBuildPath );
IMPLEMENT_FUNCTION( APathNodeIterator, INDEX_NONE, execGetFirst );
IMPLEMENT_FUNCTION( APathNodeIterator, INDEX_NONE, execGetPrevious );
IMPLEMENT_FUNCTION( APathNodeIterator, INDEX_NONE, execGetCurrent );
IMPLEMENT_FUNCTION( APathNodeIterator, INDEX_NONE, execGetNext );
IMPLEMENT_FUNCTION( APathNodeIterator, INDEX_NONE, execGetLast );
IMPLEMENT_FUNCTION( APathNodeIterator, INDEX_NONE, execGetLastVisible );
IMPLEMENT_FUNCTION( APawnPathNodeIterator, INDEX_NONE, execSetPawn );
