#include "FindHerGameMode.h"
#include "FindHerCharacter.h"
#include "UObject/ConstructorHelpers.h"

AFindHerGameMode::AFindHerGameMode()
{
    // Use C++ character directly; when BP_FindHerCharacter exists, override in BP subclass
    DefaultPawnClass = AFindHerCharacter::StaticClass();
}
