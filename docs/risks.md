# Risks

Objective: Develop a motion-capture game where players use motion-capture equipment to interact with enemies.

Ranking: Likelihood/Impact (H/M/L) and why.

R-1 technical, H/H: (Tracking feature unreliable; core game functionality relies on it).
The game prototype supports mouse-based interaction, but motion capture tracking still needs to be validated with the intended equipment and player movements. Incorrect tracking or missed inputs could make the core gameplay unresponsive.
Owner: Charlie Tolls
Mitigate: Test tracking with different players and movements using the intended motion capture equipment.
Trigger: Repeated missed or incorrect detections during testing.

R-2 team, M/H: (Concurrent development; merge conflicts can slow development).
As the Unreal Engine project grows, concurrent changes to shared assets, levels, and source files may cause merge conflicts or integration difficulties.
Owner: Maxwell Yang
Mitigate: Coordinate changes to shared assets, use separate branches, and review pull requests before merging.
Trigger: Repeated merge conflicts or integration failures.

R-3 technical, M/M: (Unfinished features; development dependencies can cause delays).
Although a game prototype exists, unfinished gameplay features and motion capture integration may delay dependent tasks and testing.
Owner: Maxwell McKinney
Mitigate: Prioritize essential gameplay features and motion capture integration, and refer to sprints to track progress.
Trigger: Seeing dependent tasks delayed into later sprints.

R-4 technical, M/M: (Prop design hasn’t been validated; design can interfere with tracking).
The prop design can potentially interfere with the motion capture system or make certain movements difficult to recognize.
Owner: Thanushyan Balasankar
Accept, because initial design can be adjusted during testing without preventing prototype development, so fallback is cheap.
Mitigate: Consider motion-tracking requirements while designing the prop and test the design with the intended equipment.
Trigger: The prop interferes with tracking during testing.

R-5 business, M/M: (Audience usability; unclear controls can affect demo experience).
Demonstration of motion capture technology integration may not be successful if players struggle with the controls or understanding the game.
Owner: Thanushyan Balasankar
Mitigate: Gather feedback from different groups of users and adjust gameplay and controls accordingly.
Trigger: Players require repeated assistance or no playtesting session is scheduled before gameplay is finalized.

R-6 technical, M/H: (Delay in motion capture movements; difficult controls).
The game may experience delays between players' movements and on-screen responses, leading to difficult controls for the user.
Owner: Maxwell Yang
Mitigate: Test input response times during motion capture integration and optimize performance as necessary.
Trigger: Noticeable delays during gameplay testing.

R-7 technical, M/H: (Software and hardware compatibility; incompatible dependencies can prevent integration).
Differences in Unreal Engine versions, OptiTrack plugins, or hardware configurations may prevent the game from building or functioning in the intended environment.
Owner: Charlie Tolls
Mitigate: Document required software versions and dependencies, and test the game in the intended environment.
Trigger: Build failures, plugin incompatibilities, or unsuccessful hardware connections.

R-8 technical, M/H: (Deployment reliability; packaged builds may fail outside development environments).
The game may function in the development environment but encounter errors when packaged or installed on another device.
Owner: Maxwell McKinney
Mitigate: Test packaged builds on external devices and retain previous working builds for rollback.
Trigger: Packaging failures, missing dependencies, or unsuccessful installations.

R-9 technical, M/H: (Gameplay regressions; new changes may break existing functionality).
Changes to gameplay mechanics or motion capture integration may break previously working features.
Owner: Maxwell Yang
Mitigate: Implement automated tests for core functionality and run them through CI before merging changes.
Trigger: Previously working functionality fails following a change.

Risk Review

Review the highest-ranked risks during every sprint planning meeting. Focus on which risks are most prevalent to this Sprint. Update the likelihood, triggers and mitigation plans accordingly as we progress.
