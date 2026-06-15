# Coin Collector

Coin Collector is a small Unreal Engine 5 C++ project where the player uses the default Third Person character to collect every coin in the level.

This project is configured for Unreal Engine 5.7.x and intended for your 5.7.4 editor setup.

## What is included

This repository contains the gameplay C++ layer and project configuration:

- `ACoinPickup` handles coin overlap, rotation, score changes, and sound playback.
- `ACoinCollectorGameMode` tracks total coins, current score, and win detection.
- `UCoinCollectorHUDWidget` builds a simple HUD in C++ and shows the score and the win message.

## Important note about the Third Person template

The Unreal Third Person template includes binary assets that cannot be generated as plain text in this workspace.
To use the default UE5 Third Person character as requested:

1. Open `CoinCollector.uproject` in Unreal Engine 5.
2. If the project opens as a plain C++ project, add the Third Person content pack:
   - `Add` -> `Add Feature or Content Pack` -> `Third Person`.
3. Keep the default Third Person character and map, then place coin actors in the level.

Detailed editor steps are in `docs/ue5-setup-guide.md`.

## File overview

- `CoinCollector.uproject`: Unreal project descriptor.
- `Config/DefaultGame.ini`: sets the custom game mode as the default mode.
- `Config/DefaultEngine.ini`: small engine-level project config.
- `Source/CoinCollector/CoinCollector.Build.cs`: module dependencies for gameplay code and UMG.
- `Source/CoinCollector/CoinCollector.cpp`: registers the game module.
- `Source/CoinCollector/CoinCollectorGameMode.h/.cpp`: score tracking, HUD setup, and win detection.
- `Source/CoinCollector/CoinPickup.h/.cpp`: rotating collectible coin actor.
- `Source/CoinCollector/CoinCollectorHUDWidget.h/.cpp`: simple HUD built in C++.
- `Source/CoinCollector.Target.cs`: runtime target settings.
- `Source/CoinCollectorEditor.Target.cs`: editor target settings.
- `docs/ue5-setup-guide.md`: level setup and testing steps in the Unreal Editor.
