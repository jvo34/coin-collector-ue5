# UE5 Setup Guide

This project is designed to stay simple and beginner-friendly.

Target engine version: Unreal Engine 5.7.4.

## 1. Open the project

1. Open `CoinCollector.uproject` in Unreal Engine 5.
2. Let Unreal build the C++ module.
3. If Unreal prompts for an IDE project refresh, allow it.

## 2. Add the Third Person feature pack

If the project does not already contain the Third Person character and level pieces:

1. In the Unreal Editor, click `Add`.
2. Choose `Add Feature or Content Pack`.
3. Select `Third Person`.
4. Add the feature pack.

This gives you the default playable third person character requested by the design.

## 3. Set up the level

1. Open your main map.
2. Keep the default Third Person player start and character.
3. Drag several `CoinPickup` actors into the level.
4. Spread them across platforms or along the path.
5. Optionally assign a coin sound to each placed coin actor using the `Collect Sound` property.

## 4. What the coin actor needs

Each `CoinPickup` already includes:

- a sphere overlap trigger
- a static mesh component
- slow rotation in `Tick`
- score reporting to the game mode

You can optionally adjust:

- `Rotation Speed Degrees`
- `Collect Sound`

## 5. What to test

1. Press Play.
2. Move with the default Third Person controls.
3. Touch a coin.
4. Confirm the coin disappears.
5. Confirm the score in the top-left increases by 1.
6. Confirm the sound plays if assigned.
7. Collect all coins.
8. Confirm `You Win!` appears in the center of the screen.

## 6. Beginner-friendly extension points

If you want to expand later, the safest next additions are:

- a restart button after winning
- a simple title screen
- different coin values
