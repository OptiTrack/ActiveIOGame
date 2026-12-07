# Design

## Overview

"OptiTrack ActiveIO Game" is a working title for a small arcade-style demo game for
OptiTrack's ActiveIO motion tracking, intended for trade-show and in-office
demonstrations. The game is being developed in Unreal Engine 5.8.1, with a
tracked gun prop intended for aiming and firing the weapon.

**Current state:** This repo contains an Unreal Engine project with a playable
target-shooting prototype. Players can interact with targets using the mouse,
causing targets to disappear and respawn. ActiveIO integration remains to be
validated. OptiTrack's earlier demo (UE 5.0) is a reference only, not a base.

## Architecture

**Planned ActiveIO architecture.** C4 level 1 (context):

```mermaid
flowchart LR
    Player([Player]) -- aims and fires --> Gun[Tracked gun prop]
    Gun -- tracked by --> Hardware[ActiveIO hardware]
    Hardware --> Motive[Motive]
    Motive -- tracking data stream --> Plugin[OptitrackLiveLink plugin]
    Plugin --> Game[Game - Unreal Engine]
    Game -- video --> Screen[Vertical screen]
```

- Game: the Unreal Engine 5.8.1 project.
- Motive: OptiTrack software that supplies tracking data.
- OptitrackLiveLink plugin: OptiTrack's Unreal plugin that brings tracking data
  into the game. Downloaded separately from OptiTrack's website.
- Other tracking components: TBD (see Open questions).

**Current prototype architecture.** Mouse input temporarily replaces the
tracked gun, allowing gameplay development independently of motion capture
hardware.

```mermaid
flowchart LR
    Player([Player]) --> Mouse[Mouse input]
    Mouse --> Game[Game - Unreal Engine]
    Game --> Targets[Target interaction]
    Targets --> Respawn[Target removal and respawn]
    Game -- video --> Screen[Screen]
```

## Interfaces

ActiveIO interface details remain unconfirmed and are tracked under Open
questions. Temporary mouse input is implemented in the prototype.

- **Aiming input:** Tracking data from ActiveIO hardware, delivered to the game
  through Motive and the OptitrackLiveLink plugin. Data format and
  configuration: TBD.
- **Trigger input:** A trigger built into the gun prop, using GPIO/ActiveIO
  technology. Which hardware provides the signal and how it reaches the game: TBD.
- **Temporary input (prototype):** Mouse clicks interact with targets, causing
  them to disappear and respawn. This allows gameplay to be tested before
  motion capture hardware is integrated.

## Data

The prototype maintains target state during gameplay. Per docs/requirements.md,
scores are intended to reset each session and online leaderboards are a
non-goal. What, if anything, persists (e.g., settings) will be decided as
gameplay takes shape.

## Deployment

**Status:** The Unreal Engine prototype is available in the repository. The packaged build is not being uploaded to GitHub because of its file size. It will be shared through Google Drive. Distribution and external installation testing remain to be confirmed.

**Production target (walking skeleton, week 10):** A packaged Windows build of
the game, distributed through an alternate download lacation and installed
and run on a device outside the team by an OptiTrack partner contact (a TA or
peer is the fallback if no partner is available). The repo and its Releases page
are owned by OptiTrack. The student team has write access and publishes releases.

**Build Commit:** 31a0364 - Fixed Material for Bullet

**Release Channel:** Google Drive

**Build Link:** https://drive.google.com/file/d/1Pfc65lGk1ce-Ir8bgyQ-WqckFPxKU7MU/view?usp=sharing

**Who agreed:** Partner agreement remains to be confirmed. Charlie was assigned
to ask the OptiTrack project partners on 2026-11-02 whether they would run the
prototype in week 10.

**Limitations:** The packaged build does not currently play background music or laser-shot sound affects, however the drone-hit sound effects are working.

**External Testing Status:** Pending

**Rollback (planned, untested):** If a release is bad, unpublish or delete it and
keep the previous release as the downloadable version.

## Open questions

- Does Motive run on the same PC as the game, and how is the plugin configured?
- Which hardware provides the trigger signal (GPIO, ActiveIO, or both), and how
  does it reach the game?
- What other components, besides Motive and the plugin, are needed?
- Who outside the team will run the week-10 build, and has OptiTrack agreed?
- Will we reuse any assets or code from OptiTrack's earlier demo (UE 5.0)? If so,
  does the inherited-codebase audit apply?

## Deferred decisions

- Final game concept and name (currently a working title).
- What data persists, if any.
- Settings, difficulty, and environment options (see docs/requirements.md).
