# OOP-Project
Conducting this repo for the OOP Project-Fall 2026

## Adi's Phase 2 classes

Phase 2 implementation on branch `Adi`. The four headers now contain header-only
implementations and the public inheritance requested in `Inheritance.md`:

- [MenuItem.h](MenuItem.h)
- [Drink.h](Drink.h)
- [Dessert.h](Dessert.h)
- [MainDish.h](MainDish.h)

The brief uses `Dessert`, so that spelling takes precedence over `Desert` in the
task image. Variables, parameters, enum values and functions use camelCase;
class names retain the assignment's spelling.

- [Review and integration notes](adiPhase2/reviewNotes.txt)
- [Names to share with the group chat](adiPhase2/groupChatReport.txt)
- [Adi's class diagram section](adiPhase2/classDiagram.svg)
- [Editable Graphviz diagram source](adiPhase2/classDiagram.dot)

Compile with C++17 or later. `Money.h` and `Rating.h` are teammate dependencies;
their fetched versions still contain declarations only. Isolated tests passed
with test-only dependency implementations, outside this repository. Full team
integration remains to be tested when those implementations are available.
The assembled team project on `main` uses the `Taha, First Try` directory; replace
its old copies of these four headers during integration.

This is Adi's portion, to be combined with the team's other classes and complete
diagram. The course brief prohibits AI-generated submission code; these files
are a design reference for review and learning.
