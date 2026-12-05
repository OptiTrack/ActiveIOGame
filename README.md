# Optitrack ActiveIO Game

The Optitrack ActiveIO game is designed to demonstrate OptiTrack's motion
capture technology through interactive gameplay. The current prototype
supports mouse-based target interaction.

## Installation

### Prerequisites

- Windows
- Git
- Unreal Engine 5.8
- Visual Studio 2022

1. Unreal Engine opens the `ProtoLvl` level by default. If it doesn't,
   open it from the Content Drawer.
2. Click Play in the toolbar.
3. Left-click to shoot targets and right-click to reload. Destroyed
   targets award points, and new waves fly in.

I deleted the test clone afterwards. Your working copy wasn't touched.

Cogitated for 9m 54s · done 3:02 PM

❯ give me the edited instructions. keep the same format

Here's the full README with the fixes applied:

# Optitrack ActiveIO Game

The Optitrack ActiveIO game is designed to demonstrate OptiTrack's motion
capture technology through interactive gameplay. The current prototype
supports mouse-based target interaction.

The OptitrackLiveLink plugin is intended for motion capture integration
and can be downloaded from the OptiTrack website. It is not required
by the current mouse-based prototype.

### Setup Steps

1. Clone the repository:

   ```bash
   git clone https://github.com/OptiTrack/ActiveIOGame.git
   cd ActiveIOGame
   ```

2. Install Visual Studio 2022 with the required components by importing
   the repository's `.vsconfig` file through Visual Studio Installer
   Visual Studio project files. On Windows 11, this option is under
   Show more options. If it does not appear, open the Epic Games
   Launcher once so it registers `.uproject` files, then try again.

5. Open the generated `Prototype_Capstone.sln` file in Visual Studio.

6. Select the following build configurations:
   - Configuration: Development Editor
   - Platform: Win64

7. In Solution Explorer, right-click the `Prototype_Capstone` project,
   select Build, and wait for compilation to finish.

8. Open `Prototype_Capstone.uproject` to launch the project in

1. Unreal Engine opens the `ProtoLvl` level by default. If a different
   level is open, open the Content Drawer and open `ProtoLvl`.
2. Click Play in the Unreal Engine toolbar.
3. Left-click to shoot targets and right-click to reload. Destroyed
   targets award points, and new waves of targets fly in.

Motion capture equipment is not required to run the current
mouse-based gameplay demo.

## CI

Continuous integration is managed through GitHub Actions.
Workflow configurations are located in `.github/workflows/`.
