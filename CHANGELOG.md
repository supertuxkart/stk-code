# Changelog
This file documents notable changes to SuperTuxKart across versions since its inception.

It should be kept in mind that some versions have a less complete changelog than others, and that this changelog does not list the details of the many small bugfixes and improvements which together make a significant part of the progress between releases.

For similar reasons, and because some features are vastly more complex than others, attributions of main changes should not be taken as a shortcut for overall contribution.

## SuperTuxKart Evolution (work in progress)

### Gameplay
* Add a fifth difficulty level, for more gradation between easiest and hardest, by Alayan
* Increase the time to reach maximum steering in lower difficulties, by Alayan
* Reduce the duration and fade-out time of the startup boost, by Alayan
* Slightly reduce rescue duration, by Alayan
* Allow braking while accelerating, by Alayan
* Ensure the AI is bound by the same durations as the player to change steering, by Alayan
* Make the boosts from ground zippers and zipper powerups distinct (the ground zipper type not giving an off-road bonus), only applying the better one, by Nomagno
* Use the ground zipper boost type for the startup boost, by Alayan
* New multi-level handicap system, with 7 handicap levels from 4% penalty to 28% penalty, by Alayan
* Make handicap usable in single-player, by Alayan
* Prevent validating laps driving backwards (provided at least two correctly placed checklines), by Alayan
* Prevent texture slowdown and reverse speed cap from fully multiplying, by Alayan
* Don't prevent getting a startup boost because of inputs made before the countdown phase, by Alayan
* Add a new optional 'fire backward' input ('look back + fire' remains supported), by Alayan
* Reset all speed boosts and remove immunity when a kart is rescued, by Alayan
* Reduce the speed below which the kart auto-brakes if there is no acceleration input from 5 to 3, by Alayan
* Make the default lap number of a track depend on difficulty, by Alayan
* Reduce the default bomb duration from 30s to 20s, by Alayan
* Allow the bomb to be transferred to any other kart (removing the previous owner exception), but only after a minimum time has elapsed (corresponding to the bomb's growing in size after being attached), by Alayan
* Make the anchor's initial speed loss less significant and its ongoing effect on acceleration more significant (higher weight and duration), by Alayan
* Ensure karts don't rescue on top of each other, by Alayan
* Ensure rescue only position karts on driveable ground, and not too close to an edge, by Alayan

#### Physics
* Make the restitution curves (used when a kart rebounds on something) smoother and reduce the strength of rebounds at high-speeds, by Alayan
* Uniformize jumping characteristics of karts (previously, heavier karts would have a much easier time taking off), by Alayan
* Push karts upright much quicker when only some wheels touch the ground, by Alayan:
  - Detect whether applying a stabilizing force aligning with gravity would help the flying wheels to touch the ground,
  - Apply roll correction when the kart is on its left or right side,
  - Also apply pitch correction when both front wheels or back wheels are flying and the kart is not beginning a jump.
* Great improvements to the kart-on-kart collision logic, by Alayan:
  - Prevent two colliding karts from locking into each other
  - Make it easier to push another kart and make kart weight more meaningful
  - Help karts keep their direction during and after a collision
  - The pushing strength of a kart still affected by the impulse from a previous collision is halved
* Reduce the steering change rate when a drift is active, by Alayan
* Prevent the kart falling speed from increasing without limits during long falls, by applying pseudo-air-friction to the vertical component of a flying kart's movement, by Alayan

#### Powerups
* Rebalance all powerup probabilities, by Alayan:
  - Account for the new powerups
  - Reduce how much karts in average and bad positions attack each other
  - Make it possible to get some powerups by 2
- Avoid basketballs, parachutes, triple zippers with 2 or 3 karts
* Introduce a restricted randomness system, that seamlessly reduces streaks of good or bad luck, by Alayan
* Extend the early item timeout to parachutes and nitro-hacks, give a zipper instead of a bowling ball, by Alayan
* Don't give basketballs if some karts have already finished the race, by Alayan
* Replace swatters and bowling balls by gums during the early item timeout phase, by Alayan
* Don't apply the early item timeout in non-racing modes, by Alayan
* Make the swatter less oppressive, by reducing its held duration, the time loss from squashing, and slightly its reach, by Alayan
* Activating a swatter with a gum shield active now pops the shield into a ground gum, by Alayan
* Reduce the bubblegum shield duration and the flashing time before it drops, by Alayan
* Prevent the duration of bubblegum shields from stacking infinitely and fix Nolok's bubblegum duration stacking, by Alayan
* Speed up basketballs (especially when far from the leading kart), by Alayan
* Reduce the basketball bouncing intervall and make the transition to fast-bounce mode seamless, by Alayan
* Prevent basketballs from squashing karts protected by a shield, by Alayan
* Make cake speed relative to the user's kart speed, by Alayan
* Give a 50% off-road bonus to zippers (halving the texture slowdown effect), by Alayan
* Reduce the max speed boost from the zipper, by Alayan
* Enable the "shield restrict weapon" mode for the gum shield: using attacking powerups will drop the shield, by Alayan
* New nitro-hack powerup, by Alayan:
  - It can steal some nitro from karts ahead. The nitro of karts ahead can become negative as a result. If there is no karts ahead, a small amount of nitro is generated and given.
  - It activates a boosted nitro mode, represented by the nitro bar and exhaust turning green instead of blue.
  - It appears at a higher rate for players in front, but it is strongest for players at the back.
* New electro-shield powerup, by Alayan:
  - When active, provides a small top speed boost and a huge acceleration boost.
  - Also acts as a shield against most threats (not ground gums). It gets disabled upon a hit.
  - Gives a 35% off-road bonus (non-cumulative with other such bonuses)
* New mini-wish powerup, by Alayan:
  - Gives the player a choice between three weaker versions of standard powerups: zipper, bubblegum and cake.
  - The mini-zipper gives less speed, the mini-gum lasts shorter and drops smaller ground gums, the mini-cake is slower and has no area-of-effect.
  - The first press locks the mini-item choice, the second uses it.

#### On-track items
* Significantly reduce the nitro and gift box respawn times, by Alayan
* Big nitro cans give 2.5 nitro units instead of 3, by Alayan
* Introduce a new "air nitro" can, giving 1.5 nitro units, specifically designed to be placed mid-air after jumps, by Alayan
* Add small ground bubblegum, and make small nitro can switch into them when the swapper is used, by Alayan
* Use the kart hitbox size when determining if an on-track item has been touched, by Alayan
* Give a different hitbox size to different on-track items (instead of a generic collect distance) to closely match visual touching and collection, by Alayan
* Prevent ground gums from being activated if the kart is simply flying above them, by Alayan

#### Kart characteristics
* Introduce a new kart class, slightly lighter and slower than medium, but with better handling and a drift bonus, by Alayan
* Make it more difficult for all kart classes to take curves, and increase the differentiation between kart classes, by Alayan
* Increase the base maximum speed without boosts (from 26.25 to 28 for heavy karts), by Alayan
* Transfer some of the skidding engine power boost to base power, to make drifting less important for quick acceleration, by Alayan
* Ensure heavier karts have more total power on first gear for soccer pushing-contests, by Alayan
* Make the duration of kart explosions depend on kart class, by Alayan
* Make the speed reduction necessary to remove a parachute depend on kart class, by Alayan
* Make the anchor's initial speed loss depend on the kart's weight, by Alayan
* Reduce the turn-radius penalty of active drifting, by Alayan
* Make the maximum turn-radius during drifting similar for all kart classes, by Alayan
* Make the minimum turn-radius at low speeds more similar for all kart classes, by Alayan
* Apply turn-radius limitations to the reverse-gear, by Alayan
* Rework nitro consumption and boost, by Alayan:
  - Make it so that the lighter the kart, the bigger the speed boost (previously, heavier karts got a bigger boost but with much higher consumption) and adjust per-class nitro consumption rates in consequence (helping light karts to use all the nitro they collect)
  - Reduce the bonus duration (full-boost lasting beyond active consumption) and the fade-out duration,
  - Decrease the base nitro consumption rate,
  - Reduce the max nitro stockpile from 20 to 15
* Reduce the speed boost from the first-level (yellow) and second-level (red) drifts, by Alayan
* Reduce the duration necessary to trigger a second-level (red) drift, by Alayan
* Introduce a third-level (purple) drift, by Alayan:
  - Longer activation time, but higher boost strength and duration
  - Also provides a 20% off-road bonus (non-cumulative with other such bonuses)
* Prevent skidding bonuses cumulating during fadeout, by Alayan
* Prevent kart chassis from colliding into the ground at high speeds, by Alayan
* Multiply all engine power boosts by a kart-class specific factor, by Alayan
* Increase turn-radius at a given speed in lower difficulties or with handicap (the turn radius at max speed is still lower than in max difficulty or without handicap), by Alayan
* Make several adjustments in lower difficulty levels, by Alayan:
  - Apply a relative decrease to the strength of all speed boosts
  - Reduce the nitro consumption rate
  - Increase the time required to accumulate the higher level drift boosts
  - Make the turn ratio for a given speed slightly worse to keep this aspect of kart classes relevant
* Make reverse top speed more stable, by Alayan

#### Battle mode
* Remove the minimum kart number and minimum arena size for spare tire karts, by Alayan
* Completely rework the spare tire karts spawn logic and parameters in 3 Strikes Battle, making their spawn more reliable and common, by Alayan
* Increasing the respawn time ratio for item boxes compared to the race time, for a final respawn time of 5s instead of 6s, by Alayan

#### Soccer mode
* Reset kart state after a goal (nitro and held powerup are preserved), by Ban1p7 and Alayan
* Use different respawn times for item boxes and nitro compared to racing mode, keeping nitro similar to 1.x and increasing item box respawn time from 2s to 2.5s, by Alayan
* Keep swatters active after a squash (previously, they would be removed like in battle mode), by Alayan


### General
* Double physics FPS from 120 to 240, by Alayan
* Make various things, such as item rotation speed and the minimum nitro burst, independent from physics FPS, by Alayan
* New powerup audio code, by Alayan:
  - Use a shared pool of audio sources to drastically reduce how many are used, and prevent running out of sources
  - Don't interrupt a kart's powerup sound effect when collecting or using a new powerup
  - Better code organization, avoiding the mixing of gameplay and audio management
* Correctly fetch the number of relevant tracks for achievements, by Alayan
* Add new achievements for the completion of egg hunts, by Alayan
* Make many more parameters modifiable in configuration files, by Alayan
* Remove AbstractKart for cleaner code, by Fouks
* Make checklines taller by default and make their height customizable by track-makers, by Alayan
* Add kart explosion to the effects supported by scripting, by Alayan
* Use Evolution-specific locations for the user config, screenshot, replays, cached textures, custom GPs, and addons folders, by Alayan
* (WIP) Exclude GUI files from server builds, by Alayan and virophagesp
* A lot of code clean-up, by Alayan

#### Replays
* Support new attachments, powerups, and purple drifts in replays, by Alayan
* Replay speed control, by Schrowd:
  - Allow to speed-up, slowdown, or pause the replay playback at will when it watch-only mode
  - Ensure that kart animations and animations from the world obey the speed playback setting

### Graphics
* Mix skid particles to warn that the next drifting level is almost ready, by Alayan
* Support for new kart animations, by Alayan:
  - New dedicated podium animations that are played on GP podiums
  - False start animation that is played if the player gets a start penalty
  - Neutral end animation for karts finishing in middle positions, for draw in Soccer or CTF, and for good but not winning positions in FFA
  - Hurt animation, for a kart that is hit by an explosion
  - Happy animation, for a kart that successfully hits another kart
  - Introductory animation in kart selection, played before the main selection loop
* Allow enabling kart headlights for all karts, by Alayan
* Keep the nitro light active as long as there is a nitro speed boost, by Alayan
* Generic support for custom visual variants of kart attachments, by Alayan
* Add support for attachable library nodes, allowing to load complex visual elements independently from the track, by Alayan:
  - Load templates for nodes to use as attachable library nodes, which can be copied as needed to create new instances
  - Decouple animated texture handling from track
* Allow clearing individual light nodes before the end of the race, by Alayan
* Remove the animated character option, always enabling such animations, by Alayan
* Allow library nodes to use conditional visibility (appearing based on scripting functions such as reverse status, difficulty, etc.), by Alayan
* Improve the swatter visual aiming (always smooth changes without sudden jumps, no tracking of distant karts), by Alayan
* Increase the point-lights limit from 32 to 128 and improve light selection when the limit is hit, by Alayan
* Cull lights too far behind the camera plane to be casting light on the scene, by Alayan
* Other minor enhancements (better display of the bomb's clock handle, reduced visual squashing factor...)

#### Camera
* Increase the default camera FoV from 80 to 90, by Alayan
* Make it possible to speed up the free camera, by 211ruben
* Improve the behavior of the free camera during pauses and movement in multiple axes, and allow it to be locked in position, by Alayan
* Make splitscreen FoV depend on the main camera FoV setting, accounting for the relative aspect ratio, by Alayan

### User Interface
* Update the kart skill displays, by Alayan:
  - Handle the new kart characteristics and handicap levels
  - Many changes to improve the visual scaling of the values
  - Take into account multiple additional factors for the nitro-efficiency skill
  - Add a drifting skill

#### In-race UI
* Support the display of boosted nitro and negative nitro for the Nitro-Hack, by Alayan
* New speedometer, that can display a maximum speed of up to 55 (up from 40), by Alayan
* Support the display of wide powerup icons, for the Mini-Wish, by Alayan
* In Egg Hunt mode, show collected on the minimap, by TuxFan53
* Do not display the wrong way message for karts moving very slowly, by Alayan


### Tracks and modeling

#### Tracks
* Support for the preliminary version 8 track format, with backward compatibility to versions 6 and 7 preserved, by Alayan

#### Karts
* Support for the preliminary version 4 kart format, with backward compatibility to versions 2 and 3 preserved, by Alayan

#### Other 3D Art
* New bomb model, by Sven
* New swatter model, by Sven
* New hammer model for Nolok, by Sven
* Electro-shield animated model, by Sven

## SuperTuxKart 1.5.1

### Networking
* Add TV cameras as a camera option when watching soccer games in spectator mode, by LLS
* Add a 'help' command for use in server lobbies, by Alayan
* Update CA certificates used by cURL, by Nutzboi

### General
* Many improvements for localization:
    * Make the name of skins translatable, by Alayan
    * Make the server messages when signing in translatable, by Alayan
    * Use context to allow for different translations of the same English string when relevant, by Alayan
    * Full translation support for server answers to chat commands, and greatly improved base English messages, by Alayan
    * Move all URLs out of translatable strings, by Alayan
    * Make the screenshot notification translatable, by Alayan
    * Minor improvements to some English source strings, by Alayan and others
* Add optional support for Opus audio files, by Abedegno
* Support using the command line to set the user-adjustable graphical parameters that were missing as command line options, by Alayan
* Add a command line option to directly set a graphical preset, by Alayan
* Sanitize characters that are illegal in file names when using installaddon, by Nutzboi
* Support calibration offsets for wiimotes, by qduff
* Avoid waiting on spectators to start games in online servers, by Bcfworld
* Properly handle Unicode clipboard data on Windows, using SDL2's built-in functions, by Nutzboi
* Allow the game to parse a list of benchmark replay files from config and to select which one to use at runtime or through the command-line, instead of hardcoding the file name, by Alayan
* Fix a crash that would happen when changing resolution after having played with seasonal hats on, by Alayan
* Reduce RAM usage when generating the skybox during track loading, by virophagesp
* Various code quality improvements and minor bugfixes, by Alayan and others

### Graphics
* Fix a regression where an increase of the 'Image Quality' setting would decrease the anisotropic filtering level, by Alayan
* Enable high-quality mipmaps as soon as high-quality

### User Interface
* Add support for page-up, page-down, home and end keys in lists, by Alayan
* Add a scrollbar to the server lobby chat, by Bcfworld
* Better paging support in the server lobby chat, by Alayan
* Resize kart icons on the left if the number of karts changes, by Wilmaster
* When renaming, prefill the textbox with the current name, by Brice Albiol
* Add tooltips for disabled options during a race, by Brice Albiol and Alayan
* Ensure tooltips don't overflow, by Brice Albiol and Alayan
* Allow mouse wheel scrolling if the cursor hovers over a list even if another element has focus, by Alexander Klimov
* Display more settings in the benchmark end-screen, by Alayan
* Prevent showing a render resolution factor in UI that's unsupported with the current renderer, by Alayan
* Improvement to the layout logic for track and kart selection when having many addons, by Alayan
* On common OSes, hide the OS username when displaying the ghost replay's path, by Fouks
* Use standard MessageQueue notifications for the screenshot notification, by Alayan
* If the player selects the 'random kart' option, pre-select it next time rather than whichever kart was randomly picked, by Alexander Klimov
* Always offer the monitor's refresh rate as an option in the FPS limiter, and slightly update the default limits, by Alayan
* Display an unlimited number of goals in soccer result UI, with list scrolling if needed, by Alayan
* Better display of conflicts between keyboard configs: only check conflicts with configs that are enabled, but show every potentially conflicting input, not just the fire input, by Alayan
* Various minor UI fixes, by Alayan and others

### Tracks and modeling

#### Tracks
* Fix an egg that was very difficult to collect (due to collision issues) in the Black Forest intermediate egg hunt, by Sven

#### Arenas
* TV spectator cameras for all soccer fields, by LLS and Sven


## SuperTuxKart 1.5 (20. October 2025)

### Networking
* Improve the track-voting logic when no majority is achieved, by kimden
* Prevent tracks missed by spectators from limiting the choice of active players, by kimden
* Make bot indices start from one, by JipFr
* Improvements to the rating formula for ranked play, by Alayan
* Various bugfixes, by kimden

### Gameplay
* Fix start positions for negative sideward distances, by kimden
* Make the rescue bird place the kart towards the ball in soccer mode, by Snoker101
* Fix a very rare bug where the anchor slowdown was ignored if triggering an instant speed boost on the same physics frame, by Alayan

### General
* Make the game's window resizable in all menu screens, by Benau and CodingJellyfish
* New benchmark mode, by Alayan:
    * Can be run with a few clicks, allowing to easily test the performance of various settings or to compare different systems
    * Robust performance metrics that better reflect the impact of varying frametimes than Average FPS and 1% Lows.
    * Results are displayed along the active graphics settings, and detailed results can be saved to file
* Add the benchmark mode to commandline options, by ektor5
* Fix incorrect unlock information in Story Mode after a Grand Prix, by CodingJellyfish
* Make the progression of audio levels geometrical and increase default steps, allowing to set lower audio levels and better accuracy for low audio levels (especially useful for headphone users), by Alayan
* Fix drive-on sound from materials being played when the game is paused, by Alayan
* Make the switch powerup sound effect global, by Alayan
* Fix a crash trying to read replays when the random starting position setting is enabled, by Alayan
* Handle track names with spaces in the replay reader, by Alayan
* Enable smooth scrolling for Irrlicht, by CodingJellyfish
* Add launchable tag and use rDNS format for AppData file, by AsciiWolf
* Fix the last lap music sometimes failing to play, and improvements in the last lap music transition, by Alayan
* Tweaks to the camera, by CodingJellyfish
* Various build system updates, by deveee, tobbi, ognevny and others
* Various compiler fixes, by heirecka, limburgher, nyllet and others
* Substantial changes improving code quality, by Alayan and kimden
* Ensure proper compilation with newer build environments, especially with cmake 4.0, by deveee
* Include glitchless world-record replays for standard tracks, by Haenschen
* New fonts to allow rendering several new languages (Georgian, Hindi, Bengali)
* Update Wiiuse library to 0.15.6, SIMD-e to 0.8.2, MojoAL to latest (a9e2f30)
* Various tweaks, bugfixes and code-quality improvements

### Graphics
* Many many improvements to the Vulkan renderer, by Benau and CodingJellyfish
* Improve the accuracy of the framerate limiter, by Benau
* Add more maximum framerate options to the built-in framerate limiter, by Benau
* Add some graphical effects for legacy video drivers, by Benau
* Improved animations for the parachute and bubblegum shield, by Semphris
* Add spotlights, by CodingJellyfish
* Replace inaccurate normal compression algorithm with Octahedron Normal Vector, by CodingJellyfish
* Fix the Screen-Space Reflection shader, by CodingJellyfish
* Fix and improve the Screen-Space Ambient Occlusion shader, by CodingJellyfish
* Implement Percentage-Closer Soft Shadows, by CodingJellyfish
* Guarantee an overall bone limit of 2048 for skinned mesh (up from 1024), by CodingJellyfish
* Improve Cascaded Shadow Mapping, by CodingJellyfish and Alayan
* Improve the performance of scene node iteration, by CodingJellyfish
* Various improvements to the automatic computations of Level of Detail (LoD) distances, by Alayan
* Enable new higher LoD and shadows settings, by Alayan
* Integrate LoD (Geometry Detail) settings in the graphics presets, and add a 7th graphics preset, by Alayan
* Prefer displaying a lower quality LoD model over switching to a higher quality one when too close, by Alayan
* Allow to run the game's render resolution at higher than native (up to 200%), by Alayan
* Remove the distance limit on the display of on-track items (such as gift boxes), by Alayan
* Improve image quality on low and medium presets with better anisotropic filtering, by Alayan
* Various bugfixes and improvements, by zmike, Icenowy and others

### User Interface
* Allow users to select favorite karts/tracks/arenas, by Alayan and CodingJellyfish
* Five new skin variants for Cartoon, and a new Desert skin variant for Classic, by Alayan and CrystalDaEevee
* Allow displaying more elements in kart and track selection, and ensure there is no need to scroll to pick a game mode, by Alayan
* Improve the skin selection UX by separating "base theme" and "skin variant" selection, by Alayan
* Add a new Display tab in the Settings, by Alayan
* Allow to switch the active rendering engine from the options menu, by Benau and Alayan
* Allow users to search karts/arenas, by CodingJellyfish
* Allow users to group karts by kart classes, by CodingJellyfish
* Allow to rate addons with a keyboard or a controller, and notify when trying to rate an addon while not logged in, by CodingJellyfish
* Improve the typing bars, especially for the coal theme, by Alayan
* Implement a blog announcement system in the Online screen, by CodingJellyfish
* Various UI layout improvements (especially for 'tall' resolutions), by CodingJellyfish
* Improve the spinner, label and icon-button text-sizing logic to avoid overflows with some language/font size combinations, by Alayan
* Add an always visible random track button in track selection, by Hanuko33 and Alayan
* Generate higher resolution texture for scalable fonts, by CodingJellyfish
* Fix for multiple keyboard navigation issues, by Alayan
* Better scaling for font size and for race UI elements across different aspect ratios, by Alayan
* Various enhancements, by QwertyChouskie, Nomagno, Nstelt and others

#### In-race UI
* Add color and sound indicators when an elimination is about to happen in Follow-The-Leader, by Alayan
* Correctly display the remaining time in FtL when extra-time is added, by Alayan
* Show score with color on the center of speedometer in battles, by CodingJellyfish
* Display correctly themed attachment icons if the base theme has been changed before the last restart, by CodingJellyfish

### Mobile
* Don't keep the rescue button active after it stops being touched, when the finger keeps touching the screen (e. g. to handle the steering wheel), by S0nter
* Support for Apple CryptoKit, by Benau

### Tracks and modeling
* Visually improved overworld, by Sven Andreas Belting

#### Tracks
* Fix Northern Resort skybox, by CrystalDaEevee
* Various cut/checkline fixes, by CrystalDaEevee
* Fix cuts in Hacienda and Gran Paradisio Island, by Sven Andreas Belting
* Add egg hunts for Black Forest, Gran Paradisio Island and Old Mine, by Sven Andreas Belting and Alayan

#### Karts
* Update Godette face texture, by ZAQraven99
* Update karts with headlights to use spotlights, by Benau and CodingJellyfish

#### Arenas
* XR-4R3N4 (soccer field), by CrystalDaEevee
* Hole Drop (soccer field), by CrystalDaEevee, music by DernisNW
* Oasis (soccer field), by CrystalDaEevee
* New music for Las Dunas Arena/Las Dunas Soccer, by ALBatross


## SuperTuxKart 1.4 (31. October 2022)
### General
* Enable ARMv7 build for Windows, by Benau
* Restore macOS <= 10.14 support, by Benau
* Allow setting the auto-center behavior of steering wheels, by Mary
* Simplify making derivative UI skins by allowing to specify a base theme, by QwertyChouskie
* Make sure old save data is only removed after new save data is written, to avoid data losses on full drives, by Benau
* Fixed camera rotation when using the gyroscope and driving on vertical surfaces, by Benau
* Lap trial mode, by mrkubax10
* Fix a parachute powerup bug, whereby karts behind the user would still lose their shield, by heuchi
* Add an option to randomize the player starting position, by Iwoithe
* Avoid triggering other goal lines when the goal is already scored, by kimden
* And some other minor bugfixes and enhancements too small or specific to be detailed

### Graphics
* Beta Vulkan renderer, by Benau
* Add an animation to the stars displayed after a kart gets hit, by Semphris
* Add intuitive animations for the respawn of on-track items (such as gift boxes), by Semphris
* LOD optimization, by Benau
* Implement HiDPI support in SDL2 properly, by Benau
* Increase the use of on-demand loading for textures, by Benau
* Make sky particle always fall vertically (instead of perpendicularly to the player camera), by Benau

### Networking
* Make the in-server and in-game player limits independent, allowing extra slots for spectators, by Waldlaubsaengernest
* Allow using real addon karts (same hitbox and kart type as in local game), by Benau
* Sort the server list by number of real players in servers (ignoring AIs), by Benau

### User Interface
* Display per-kart difficulty in the end-screen for replays, by ldoyenard
* Add track searching to the network track screen, by Benau
* Minor enhancements and fixes in the end race screen

### Tracks and modeling
#### Tracks
* Fix broken invisible wall in Antediluvian Abysses, by Benau
* New textures in Shifting Sands, by KartOym

#### Karts
* Updated Konqi, by ZAQraven99
* Godette, by ZAQraven99 (replaces Beastie)

#### Arenas
* Balanced starting positions in all official soccer fields, by CrystalDaEevee
* Updated Battle Island and Cave X, by Typhon306


## SuperTuxKart 1.3 (28. September 2021)
### Networking
* Server bookmarks, by Benau
* Background download of addon packs, by Benau

### Graphics
* Introduce render resolution scaling for the modern renderer, by QwertyChouskie and Deve. For users with limited GPU power, this allows to get significant performance (FPS) gains at the cost of image quality. It can also allow additional graphics effects at the same performance. This is especially useful for users with high-resolution and high-DPI screens. The scaling only affects the 3D scene, the UI remains crisp at full-resolution.
* Simplification through removal of unused deprecated graphical effects, by Samuncle
* Many updates to texture-related code, by Benau
* Auto-compute Level of Detail distances for 3D models set to use LOD depending on track complexity, by Samuncle. The geometry level parameter allows partial control over the drawing distances.
* Improved screen space reflection, by QwertyChouskie

### General
* Switch port, by Mary
* Gamepad force feedback support, by Mary
* Highscore screen, by RQWorldblender
* Grand Prix highscores, by mrkubax10
* Updates to the bundled tinygettext library, by Benau
* Enable custom skidding sounds for karts, by Benau
* Greatly sped up loading of tracks with many checklines through optimization, by heuchi
* And many bugfixes and enhancements too small or specific to be detailed

### User Interface
* Display the skin-appropriate iconset without having to restart, by Benau
* Fix some issues with the options menu when used during a pause, by Benau
* Add a confirmation dialog before closing the game through the "go back" key/button, by Benau
* In the result screen, display the race position with a number with 10 karts or more, by mrkubax10
* In the result screen, display the challenge result and the requirements met or failed, by CodingJellyFish
* Many small menu and dialogs improvements, by RQWorldblender and others
* Usability and functionality improvements to the debug menu, by RQWorldblender
* Clickable URLs in text, by Benau
* Add a rainbow background to the color picker, making it more intuitive, by riso

#### In-race UI
* Add visual and sound feedback when a timed challenge or timed game is about to end, by mrkubax10 and Alayan

### Mobile
* Fix a precision issue that caused artefacted shadows, by icecream95 and Benau
#### iOS
* Use MojoAL instead of OpenAL, which iOS currently has issues with, by Benau

### Tracks and modeling
#### Tracks
* Add lap line extensions to Hacienda, Old Mine, Ravenbridge Mansion and Shifting Sands, by Benau

#### Karts
* Pepper (replaces Sara the Wizard), by ZAQraven99
* Sara (replaces Sara the Racer), by Zaqraven99
* Improved Adiumy, Emule and GNU karts, by ZAQraven99

#### Arenas
* Alien Signal, by Samuncle
* Ancient Colosseum Labyrinth, by Typhon306
* Improved Las Dunas Soccer, by Benau


## SuperTuxKart 1.2 (27. August 2020)

### Networking
* Add support for IPv6 LAN servers, by Benau
* Auto-detect client IPv4 and IPv6 support, by Benau
* Improved server creation speed and performance, by Benau
* Allow to use any addon karts online, on servers with live join enabled, by Benau. The kart has Tux's hitbox.
* Prevent undefined behaviour on battle/soccer servers with an excessive player limit, by Benau
* Use an improved rating formula for ranked play, by Alayan

### General
* Use SDL2 for window creation, allowing better gamepad support, by Benau
* Replace Fribidi by SheeBidi for RTL support, and remove the dependency to libraqm, by Benau
* Add support for in-race messages in scripting, by CodedOre
* Improved tutorial with free-flow racing (no more text interrupts), by CodedOre
* Haiku support, by AlwaysLivid
* Make the game's window resizable in-game, by Benau
* Download addon icons on-demand to speed-up the addons list loading, by Benau
* Allow theming of icons, by QwertyChouskie
* Many many bugfixes and enhancements

### Mobile
* Many minor bugfixes and compatibility enhancements
#### Android
* Use the android app bundle, allowing all tracks to be included, by Benau
* Use the native progress indicator during game data extraction, by Benau
* Add a launch splash screen, by Benau
#### iOS
* Allow server creation in-game by using only one process for client and server, by Benau

### User Interface
* Introduce element padding for skins, by QwertyChouskie
* New Cartoon skin, by LCP (art) and QwertyChouskie (code)
* Allow to rename control configurations, by GuillaumeBft
* Unthrottled keyboard navigations in menus, by Benau
* Show mobile players as such in server lobbies, using an emoji icon, by riso
* Always show the race end times in ms, by Fouks
* SVG icons support, by riso
* New tips for soccer mode
#### In-race UI
* Introduce camera settings in the options screen, by luffah
* More spectator cameras in online spectating, by luffah
* Add a minimap indicator for basket balls, by Alayan
* Add team chat for team games, by Benau
* Show the kart orientation on the soccer minimap, by riso
* Show a message once a goal is made in soccer, by riso

### Tracks and modeling
#### Karts
* New version of Kiki, by Typhon306 and ZAQraven99
* Improved karts, by CrystalDaEevee
    * Pidgin, Puffy
* Improved Beastie animation, by D_ft Kid


## SuperTuxKart 1.1 (4. January 2020)

### Networking
* Add support for IPv6 clients and servers, by Benau
* Add AI support to local networking servers, by Benau. This AI is not as strong as the normal AI due to networking lag, but should offer enough challenge for a majority of players.
* Add support for AI bots for the server host, by Benau
* Improved handling of collisions, by Benau
* Improved support for playing addons on servers, by Benau
* Support using an IPV4 domain name to connect to a server, by Benau
* Add packet loss data to the server databases, by Benau
* New management features for server hosts, by Benau
    * IP / online ID ban tables
    * Server statistics
* Make the auto-end finish time more lenient, so it doesn't tank ranking score because of another player, by Alayan
* Add a player reporting function, by Benau
* Fix a bug that allowed to exceed a server's player limit if two players connected at the same time, by Benau
* Add lobby commands, by Benau

### Race gameplay and physics
* Random spawn point in local battle mode, by Aleman778
* Allow to choose the number of AI per team in soccer, by risostk
* In CTF mode, fix a bug that prevented scoring a point when the team's flag was in its immunity state, by Alayan
* Fix a bug that could result in the finish time being shown as 0:00:00, by Alayan
* Fix a bug that made AIs, in multiplayer and low difficulty, rubber-band towards the wrong player, by Alayan. Each player now correctly has its AIs, helping a weaker player to not be condemned to the last position.

### General
* Screen space reflection graphical effect, by Samuncle
* Support unicode file paths, by Benau
* Complex text layout support, by Benau
* Add emoji support, by Benau
* Avoid "this program is not responding" warnings in Windows and Mac, by Benau
* Add a Story Mode timer, by Alayan
* Make text billboards size consistent across resolutions, by Benau
* Don't trigger road sounds when the kart is flying, by Benau
* Remove an incorrect function call that could significantly hurt performance for Mac, by Benau
* Fix a nasty bug that made several sound effects to be played at a low volume after a crash, by Alayan
* Some code clean-up, by Alayan
* Addon skin support and skin-specified font by Benau
* Structure for allowing icon themes by Benau
* Add support for custom per-kart engine sounds, by Benau
* Fix an incorrect outdated driver warning for recent AMD cards on Windows, by Alayan
* Scripting enhancements, by deveee
* Add a continue button to cutscenes (mostly useful for touchscreen devices), by deveee
* Request the use of the performance GPU on Optimus systems, by deveee
* Fixed plural forms for translations in several languages, by deveee
* Close STK if Wayland crashes, by mstoeckl
* Support nested directories for addons, by Benau
* Scripting preprocessing for STK version, by Benau
* Updated Wiiuse library to 0.15.5
* Various tweaks and bugfixes, including crash fixes

### Mobile
* Add a screen allowing to download official assets that can't be included in the release package because of size limits, by Benau
* The tutorial text is now tailored for touchscreen usage, instead of the main keyboard text, by Benau
* Enhanced acceleration handle, by Benau
* Allow changing the touchscreen controller type in race paused dialog, by deveee
* Allow for optional auto-acceleration, by deveee
#### Android
* Various bugfixes by deveee, dos1
* Screen keyboard handling improvements, by deveee and Benau
* Allow copying text from the edit box, by Benau
* STK for Android now targets the version 29 of the API (Android 10.0), up from 26 (Android 8.0)
#### iOS
* Add iOS support, by Benau
    * The Android code has been widely put to use for iOS
    * Several changes or fixes to ensure proper behavior (input, screen-scaling, and more)
    
### User Interface
* Show tips for players when loading and after race ends, by CodingJellyfish
* Better scaling of many many UI elements to large resolutions, by CodingJellyfish and others
* Show country flags for servers and players in online multiplayer, by Benau
* Add a new option to change font size on the fly, by Benau and deveee
* Add icons for the available options in the race result screens, by CodingJellyfish
* Make the highscore list scrollable, by deveee
* Display all the relevant info in the challenge dialog in Story Mode, by Alayan
* New challenge selection interface, by CodingJellyfish
* Show the number of ranking points won or lost after a ranked race, by Benau
* Separate blurring visual effects from the main graphics presets, by Alayan
* Fix incorrect text resizing in the help menu, by Benau
* Make the custom random GP option more prominent in the track selection screen, by CodingJellyfish
* Improvements to the scrollbars, by QwertyChouskie
* Allow sorting lists with the keyboard, by Benau
* Allow tooltip drawing outside of menus, by deveee
* Prevent some font scaling blur caused by non-integer offsets, by Benau
* Add a (configurable) limit to chat message frequency, by GuillaumeBft and Benau
* Allow to explicitly set the flip direction of tabs, by CodingJellyfish
* Allow to download addons from the server lobby interface, by Benau
* Allow to filter installed and non-installed addons in the addons screen, by Alayan
* Many minor tweaks and bugfixes
#### In-race UI
* Scale down the lap time indicator next to the kart icons when there are many karts, by riso
* Limit how long chat and in-race messages can be, by Benau and Alayan
* Add an option to disable in-race messages only, by Alayan
* Add an option to show everyone's items with the left characters icons, by Fouks

### Tracks and modeling
#### Tracks
 * A handful of minor graphical fixes and enhancements
 * Fixed checklines that could be missed too easily in XR591 and The Old Mine.
#### Arenas
 * Pumpkin Park, by Samuncle


## SuperTuxKart 1.0 (20. April 2019)
### Networking
* Networking support for normal race, time trial, free for all, capture the flag and soccer by Benau and hiker :
    * Access to a global server list, possibility to also create a LAN server
    * Track voting system to allow players to decide where the race will be
    * Communication between server and clients to exchange inputs and general game data
    * A lot of work on rewind code to make sure server and client are well synchronized
    * Chat lobby for general server information and discussion among players between races
    * Support for handicap, which can be changed before each game
* Spectating option for players having entered a server while a race or game is underway by Benau
* Option to join live an active game in FFA, CTF and soccer by Benau
* Global rankings by Benau (communication with main server) and Alayan (ranking formula)

### Race gameplay and physics
* New game mode Capture the Flag (online multiplayer only), by Benau
* New game mode Free for All, by Benau
* Free for All available in offline mode with AI, by Mrxx99
* Revised kart characteristics for better balance between light, medium and heavy karts by Alayan
* Better random item distribution for various numbers of karts, by Alayan and hiker
* Fix position interpolation causing some incorrect lapline validation, by Auria
* Fix kart being uncontrollable and hovering when landing on some downward slopes, by hiker and Alayan
* Mitigate a physics issue which could send a kart flying on collisions, by hiker
* Make kart turn radius based on kart class instead of kart model length (which made Adiumy unplayable and caused AI issues), by Alayan
* Revisited slipstreaming with an easier to obtain boost, especially in curves, but not as strong as in 0.9.3 when the zipper boost was incorrectly activated, by Alayan
* Ensure that nitro gives a boost as long as nitro is consumed even if the user's nitro input stops earlier, by Alayan
* Start counting the minimum nitro consumption only if there is actual nitro being used (this prevents bypassing the minimum duration by pressing the nitro key shortly before collecting a nitro can), by Alayan
* Give an engine power multiplication bonus to nitro to make it more useful at lower speeds, by Alayan
* Redesign the way parachutes work. There is now a pseudo-friction depending on kart speed that parachutes increase, by Alayan
* Greatly increase the speed of basket balls and add a dynamic element to the speed depending on the distance to the first player, by Alayan
* Reduce the duration of explosions, by Alayan
* In Follow-the-Leader, increase the countdown when the leader is affected by an explosion or is rescued, by Alayan
* Minor gameplay improvements (halve the instant speed boost from skidding, level 1 skid boost doesn't interrupt level 2 boost, fairer rubber-banding in low difficulties, boosted AI for some karts for more challenge in GPs, small balance change of GP points, more useful and consistent handicap option...), by Alayan
* Start boost/penalty moved to the set phase for smoother networking

### AI
* Improved powerup and nitro handling in AI by Alayan

### General
* Option to disable light scattering (for improved FPS), used in graphics level 3, by Partmedia
* Unlockable SuperTux challenges in Story Mode by Alayan
* Require the completion of all other challenges before the final challenges in Story Mode (fixes the 'Gate Skip'), by Alayan
* Improvements to ghost replays (more data saved, live time difference, replay comparison, egg hunt replays) by Alayan
* Kart color customization by Benau
* Multithreading contention fixes by Benau
* Local multiplayer improvements by Ben Krajancic
* Major revamp of the achievement system to make adding new achievements much easier and flexible, also fixing some related bugs by Alayan
* Store up to 5 highscores for a track/difficulty/mode/kart number combination, instead of 3
* Smooth turning for non-keyboard inputs for improved consistency between input mode by deveee
* Updated standard replays by Alayan
* Visual improvements (new skidding particles, better rescue, bubblegum flashing before ending)
* Audio improvements (crash sound depending on speed/direction, no crash sound on rescue walls, sound cue in nitro challenges)
* Fix STK incorrectly connecting to the server when the internet option is disabled, by Auria
* Include a new set of standard replays, by Alayan
* Updated WiiUse library
* Many bugfixes

### Android
* Gyroscope support by Pelya
* Numerous improvements to input on Android, including screen keyboard, keyboard, gamepads, by deveee
* Android TV support
* Improved UI and font scaling by deveee
* More compact APK thanks to png optimization, allows to have several tracks more than the 0.9.3 APK, by deveee and Alayan
* Wayland support and many other smaller improvements and fixes

### User Interface
* New networking user interface, by Benau and hiker
* New coal skin, by Alayan
* Support for collapsing widgets in UI, by Mrxx99
* Multidirectional keyboard navigation in menus, by Alayan
* Allow the disabling of keyboard configurations (making them inactive without deleting them), by Alayan
* Alternating background darkness in lists to enhance readability, by Benau
* Support text breaks into multiple line in lists, e.g. in the addons menu, by Alayan
* Improved help menu with lateral tabs and a lot more information, by Alayan
* Improved option menu with lateral tabs and a separate language tab, by Alayan
* Many improvements to the ghost replay selection list (give access to egg hunt replays, kart icon shown in the list, replay's game version shown, hide player number column by default) and dialog (allow replay comparison, show track picture, show information about the selected replays), by Alayan
* Control configurations can be disabled without being deleted, by Alayan
* Other significant enhancements (detailed progress of multi-goal achievements, reset password button, clearer checkbox status, milliseconds displayed in time-trials and egg hunts, nitro efficiency in the kart selection screen, better track info screen, better warnings when trying to do an online action with internet access disabled, hour support for GP time, default resolutions can't be used in fullscreen if unsupported by the monitor...)
* Many bugfixes and small enhancements mostly by deveee and Alayan
#### In-race UI
* New speedometer and nitro gauge, by Alayan
* Bigger minimap and new minimap display options, by Alayan
* More legible text with outlines and, for some, a bigger font, by Alayan

### Tracks and modeling
#### Tracks
* Black Forest, by Sven Andreas Belting (replacing Green Valley)
* Ravenbridge Mansion, by Samuncle (replacing Blackhill Mansion)
* Unwanted shortcuts and exploits found by several players and fixed mostly by Auria in many tracks :
    * Antediluvian Abysses, Around the Lighthouse, Fort Magma, Grand Paradisio Island, Hacienda, Minigolf, Nessie's Pond, Northern Resort, The Old Mine, Oliver's Math Class, Shifting Sands, STK Enterprise, XR591
* Smoothness issues causing collisions and kart slowdown fixed by Auria :
    * Nessie's Pond, Old Mine, Shifting Sands, Volcano Island, XR591
* Item (boxes, nitro, bananas) positions improvement by Alayan and theThomasPat :
    * Around the Lighthouse, Black Forest, Candela City, Hacienda, Minigolf, Northern Resort, Oliver's Math Class, STK Enterprise, The Old Mine, Volcano Island, Zen Garden
* Terrain slowdown works again as intended on several tracks where it was missing
    
#### Arenas
* Las Dunas Soccer, by Samuncle
* Candela City arena by Benau, based on Samuncle's track

#### Karts
* New version of Beastie, by Jymis
* New version of Kiki, by Benau


## SuperTuxKart 0.9.3 (28. October 2017)
* Reduced RAM and VRAM usage, reducing load times, by Auria and Benau
* New mesh format (SPM) optimized for space and hardware skinning, by Benau
* Code refactoring of both render pipelines, by Benau and Elderme
* Physics improvements and various physics bugfixes, by hiker
* Kart GFX improvements (exhaust and headlight)
* In-game screen recording powered by libopenglrecorder
* High quality mipmap generation, by Stragus
* New smoother camera, by Auria
* New grand prix win scene
* Gamepad configuration bugfixes
* 3 Strikes Battles : added spare tire karts
* Support input and pasting of CJK characters, by Benau
* Properly display weather effects when looking backwards, by Benau
* In the addons screen, warn if the Internet connection is disabled, by Alpt
* Display more info in the race result GUI (best lap time, difficulty and number of laps), by LoadingPleaseWait
* Allow to reload textures on the fly in artist debug mode, by Benau
* Greatly improved GP point system, by Alayan
* Make parachutes less penalizing at low speeds and more penalizing at high speeds, by Alayan
* Make the duration of parachutes from the parachute powerup depend on kart position, by Alayan
* Various improvements (starting boost effect, wall driving fixes, help page for bananas, cannon fixes, colorization shader)

### Tracks and modeling
#### Karts
* Kiki, by Benau
* New versions of Wilber and Hexley, by Jymis
* New version of Konqi, by Benau
* Removal of Elephpant
#### Tracks
* Ensure that there is a visual representation of the start line in all tracks
* All tracks drivable in reverse, with arrows pointing in the correct direction
* Candela City, by Samuncle (replaces Shiny Suburbs)
* Cornfield Crossing, by Samuncle (replaces Bovine Barnyard)
#### Arenas
* Las Dunas Arena, by Samuncle


## SuperTuxKart 0.9.2 (1. July 2016)
* Ghost replay races by Benau
* Battle mode AI by Benau
* Soccer mode AI by Benau
* Kart properties refactor by Flakebi
* Scripting work under the hood
* Tweak to challenges
* New farm track song by 0zone0ne and Krobonil
* Bugfixes

### User Interface
* TTF font rendering, by Benau
* New ruby and forest skins, by Benau

### Tracks and modeling
#### Tracks
* Antediluvian Abysses, by Samuncle (replaces Subsea)
* Volcano Island, by Ponzino
* New icy soccer field, by Samuncle and Benau


## SuperTuxKart 0.9.1 (17. October 2015)
* Many bug fixes
* Started to use scripting in tracks
* Significant audio performance improvements
* Tweak to challenges

### Tracks and modeling
#### Tracks
* Better support for driving tracks in reverse
* New track layout and improved graphics for Oliver's Math Class, by Samuncle
* Smaller tweaks and improvements to several tracks including 
    * XR591
    * Fort Magma
    * Gran Paradiso Island
    * Subsea


## SuperTuxKart 0.9 (24. April 2015)
* Fully shader-based rendering engine
* Online login which allows to:
    * connect with friends and see when they are playing
    * vote for addons
    * collect online achievements
* Grand Prix editor, including creation of random GPs 
* Different kart physics
* Add support for 'cannons' which can quickly move karts along a pre-determined path, by Auria and hiker
* Allow to leave unassigned actions when configuring inputs, by shiv05
* Fix incorrect icon scaling in portrait resolutions, by Flakebi
* Add a Free Camera (that can be moved independently from karts) for artist debug mode, by Flakebi


### Tracks and modeling
#### Karts
* Amanda, by XGhost
* Gavroche, by XGhost
* Sara the Wizard, by Samuncle (replaces Sara)
* Sara the Racer, by Samuncle
* New and improved Tux, Adiumy, Xue
* Removal of Beagle
#### Tracks
* Cocoa Temple, by Samuncle (replaces Amazonian Journey)
* Gran Paradiso Island, by Samuncle (replaces The Island)
* Graphical improvements to many other tracks
* Nicer new name for a track: Nessie's Pond (previously Scotland)


## SuperTuxKart 0.8.1 (26. November 2013)
* New Soccer mode
* New Egg Hunt mode
* Added Tutorial
* Added new Supertux difficulty
* New bubblegum shield weapon
* Add ability to save and resume Grand Prix
* Improve skid marks and nitro effects
* Wiimote support

### User Interface
* Add ability to filter addons
* New Speedometer and nitro gauge

### Tracks and modeling
#### Karts
* Xue, by JunglePenguin
* Sara, by Samuncle
* Updated Beastie and Konqi
* Removal of Mozilla
#### Tracks
* STK Enterprise by Rubberduck (replaces Star Track)
* Redesign of Minigolf, by Rubberduck
* New longer track layout and improved graphics for 'Around the Lighthouse', by Samuncle
* Gameplay and graphical updates to several tracks :
    * The Old Mine
    * Zen Garden
#### Miscellaneous
* Updated nitro models


## SuperTuxKart 0.8 (11. December 2012)
* Story mode and new challenge set
* Improved AI
* Skidding and better collision physics
* Reverse mode
* Updated menus
* New music

### Tracks and modeling
* New overworld for the Story Mode, by Auria
#### Tracks
* Green Valley, by Wolfs (replacing Tux Tollway)
* Blackhill Mansion, by Samuncle (replacing Crescent Crossing)
* New track layout and improved graphics for Shifting Sands, by Samuncle
* Gameplay and graphical updates to several tracks :
    * XR591
    * Fort Magma
    * Amazonian Journey
    

## SuperTuxKart 0.7.3 (2. November 2011)
* New graphical effects
* 3 Strikes Battles now displays lives as spare tires
* Improved bubble gum
* See progression during Grand Prix
* Transition track-making to blender 2.5/2.6
* Lots of bug fixes

### Race gameplay and physics
* New powerup 'Swatter', a green fly-swatter that squashes karts nearby and can be used to remove bombs and parachutes
* New powerup 'Rubber Ball', a giant bouncy ball that chases after the kart in first place
* Improve physics for tall karts (e.g. Adiumy)
* Improved kart control at high speeds
* Better placement of rescued karts

### Tracks and modeling
#### Karts
* Suzanne, by Cédric Archambault
* Removal of Gooey
#### Tracks
* Zen Garden, by Samuncle (replaces Secret Garden)
* Minigolf, by Mac
* Subsea, by R. Phelippeau (entirely new track despite the shared name with an older track)
* Removal of Coyote Canyon
* Removal of Skyline
#### Arenas
* Battle Island, by qubodup
#### Miscellaneous
* Added Thunderbird as race referee


## SuperTuxKart 0.7.2 (15. July 2011)
* Added in-game addon manager
* Fixed major memory leaks
* Show when you get a highscore
* Improve gamepad configuration under Windows (add ability to tell gamepads apart)
* Various other tweaks done and glitches fixed

### Tracks and modeling
#### Karts
* Beastie, by Funto
#### Tracks
* Improved Snow Peak, by Samuncle
* Improved Star Track UFO, by Rudy


## SuperTuxKart 0.7.1b (21. April 2011)
* Fix circular dependency in challenges
* Updated translations


## SuperTuxKart 0.7.1 (15. April 2011)
* Particle (smoke, splash, fire) and weather effects
* Added internet news
* Temporary invincibility after being hit
* Added support for full-screen anti-aliasing
* Basic level-of-detail (LOD) support
* Debug features for track makers
* Update to bullet 2.77
* Replace more sounds to be DFSG-compliant


* Various other tweaks done and glitches fixed

### User Interface
* Added an optional minimal race UI
* Support for live language switch
* Fixed character names that contain non-ASCII characters
* Full RTL (right to left) support
* Clearer multiplayer setup

### Tracks and modeling
#### Karts
* Beagle, by wolterh
* Emule, by Kinsu
#### Tracks
* New Fort Magma, by Samuncle
* Shiny Suburbs, by Horace (based on Thomas Oppl's City track)
* New names for several tracks, using nicer names:
  * Bovine Barnyard (previously Farm), Northern Resort (previously Snow Mountain), Coyote Canyon (previously Canyon)


## SuperTuxKart 0.7 (December 2010)
Too many to list them all. (2026 maintainer's note : ?!?)

Main points:

* Irrlicht:
  - Ported from PLIB to Irrlicht
  - Added animations to karts and some tracks
* GUI
  - Completely new designed GUI
* Other improvements
  - Allowed alternative ways/shortcuts in tracks
  - New item 'switch'

### Tracks and modeling
#### Karts
* Konqi, by Christian Framing
* New Mozilla
* Removal of Mr. Iceblock
* Removal of EvilTux

#### Tracks
* Farm, by Auria & Ville Seppanen
* Hacienda, by Samuncle
* Scotland, by Canis Lupus
* Secret Garden, by Canis Lupus
* Removal of On the Beach
* Removal of Race Track


## SuperTuxKart 0.6.2a (October 2009)
* Bugfix: STK would crash while trying to save the config file
          on Windows Vista.


## SuperTuxKart 0.6.2 (July 2009)
* Bugfix: Game could crash in rare circumstances.
* Bugfix: Restarting a GP (with the in-race menu ESC) would not subtract already allocated points.
* Bugfix: A race could be finished with an invalid shortcut.
* Bugfix: Playing a challenge after a splitscreen game would play the challenge in split screen.
* Bugfix: Items explode over void.
* Bugfix: Grass in castle arena slowed down the kart.
* Bugfix: GP result showed kart identifier instead of name.
* Improvement: there is now a 1 sec. wait period for the race result screen, avoiding the problem that someone presses space/enter at the end of a race, immediately quitting the menu before it can be read.

### Tracks and modeling
#### Karts
* Adiumy, by Abejones
* Pidgin, by cheleb
* New Nolok


## SuperTuxKart 0.6.1a (February 2009)
* Bugfix: battle mode would not display track groups.


## SuperTuxKart 0.6.1 (February 2009)
* New music for Snow Mountain.
* Fixed bug in track selection screen that could cause a crash when track groups were used.
* Fixed crash in character selection that could happen if an old user config file existed.
* Fixed incorrect rescues in Fort Magma.
* Improved track selection screen to not display empty track groups.
* A plunger in the face is now removed when restarting.
* Added slow-down for karts driving backwards.
* Somewhat reduced 'shaking' of AI driven karts.

### Tracks and modeling
#### Karts
* Puffy, by Minibjorn
#### Arenas
* Cave


## SuperTuxKart 0.6 (22. January 2009)
* New look for bananas
* New game mode : 3-Strikes Battle
* Improved user interface
* Karts now have a visible suspension effect
* Fully positional audio with OpenAL
* New music and sound effects (including engine, braking and skidding sounds)
* Better support for mods and add-ons (kart and track groups)
* New/updated translations (ga fi de nl sl fr it es ro sv)
* Allowed 'Grand Prix's of Time Trial, Follow-the-Leader, or any other mode
* Challenges are now specified and config files, and are thus easy to create by users
* Improved build system to better detect missing dependencies
* Improved shortcut-detection
* Initial work towards networking (disabled and hidden by default)
* Bug fixes and code refactor/cleanup/documentation
  - Fixed 'joystick locks' (kart would turn even if the joystick is in neutral),
    thanks to Samjam for the patch.
    
### Race gameplay and physics
* New improved physics and kart handling
* Added sharp turns
* Added collectible nitro that gives a speed boost
* The karts can no longer do wheelies and jumps
* Totally rewrote powerups (plunger, bowling ball, cake, bubblegum)
* Major improvements to AI
    
### Tracks and modeling
#### Karts
* Elephpant
* Improved Wilber
* Improved Hexley
* Removal of Penny
* Removal of Skirpy
* Removal of Yeti
* New names for some karts: Mozilla (previously Dino), Gooey (previously Sushi)
#### Tracks
* Skyline, by Robert Howie
* Snow Mountain, by Canis Lupus
* XR591, by Canis Lupus
* Race Track, by Thomas Oppl (replaces the previous Race Track with an entirely new track)
* The Old Mine, by Ivar ten Cate
* Tux Tollway, by Ivar ten Cate (replaces the previous Tux Tollway with an entirely new track)
* Improved Star track
* Removal of City
* Removal of Sub Sea
* Removal of Volcano


## SuperTuxKart 0.5 (May 2008)
* Complete Challenges to unlock game modes, new tracks and a skidding preview
* New Follow-the-Leader game mode
* New Grand Prix
* Improved User Interface
* Improved game pad/joystick handling
* German, French, Dutch, Spanish, Italian and Swedish translations
* Additional music
* Many Bugfixes including:
  - a memory leak fix (Charlie Head)
  - an AI crash fix (Chris Morris)

### Tracks and modeling	
#### Tracks
* Amazonian Journey, by Auria
* City, by Thomas Oppl
* Canyon, by Thomas Oppl
* Improvements to several tracks:
  * Crescent Crossing (previously named Little Volcano)
  * SnowTux Peak (previously named Geeko Peak)
  * Fort Magma (previously named BSODs Battlements)
  * Star Track
* Removal of Gown's Bow

## SuperTuxKart 0.4 (February 2008)
* New physics handling using the bullet physics engine
* Improved AI
* New GUI handling, including resolution switching GUI
* Improved input handling	
* Jump and look-back feature
* Additional music and main theme
### Tracks and modeling
#### Karts
* Wilber

#### Tracks
* Shifting Sands
* Improvements to 'Around the Lighthouse'


## SuperTuxKart 0.3 (May 2007)
* Highscore lists	
* Shortcut detection 	
* Improved AI
* Fullscreen support
* New penalty: bomb
* MacOSX support
* OpenAL and ogg-vorbis support
* Two new Grand Prixs	
* Improved user interface:
  - New racing interface
  - Better track map
  - Player kart dots in the track map are bigger than AI dots
  - Track selection screen has topview pictures
  - Added "Setup new race" option when a track is finished
  - Added "Restart race" option when a track is finished
  - The keyboard can skip vertical spaces between buttons
  - Better control configuration
  - Better in-game help
  - Added .desktop file for menus and icon
* Bugfixes:
  - Fixed bug in ssg_help::MinMax, which could cause a significant performance loss.
  - Fixed bug that allowed the joystick to erase the main menu
  - Fixed bug that allowed the joystick to "play the game while paused"
  - Fixed screen_manager assert failure bug
  - Fixed sound_manager assert failure bug
  - Fixed keyboard keys unable to work on the first key press bug
  - And others

### Tracks and modeling
*As 0.3 is the first release of SuperTuxKart's proper development history that is still easily found, all available tracks and karts are listed here although they are not new to this specific version unless specifically noted.*

#### Karts
* Dino
* EvilTux
* Hexley
* Mr. Ice Block
* Nolok
* Penny
* Sushi
* Skirpy
* Tux
* Yeti

#### Tracks
* Around the Lighthouse
* BSODs Battlements
* Geeko Peak
* Gown's Bow
* Little Volcano
* Oliver's Math Class
* On the Beach
* Race Track
* Star Track
* Sub Sea
* Tux Tollway
* Volcano
* The Island (new with 0.3)

## SuperTuxKart 0.2 (22. Sep 2006)
  * Significant performance improvement by using display lists
  * Improved AI
  * Support for different grand prixs
  * Too many bug fixes to list them all, but the important ones:
    * Work around for 'karts fall through track' compiler bug
    * Fixed rescue mode
  * Two new collectables: parachute and anvil
  * Track screen shots in the track select screen
  * Keyboard handling allows gradual turning
  * Improved physics (still work in progress)
    * All hard-coded properties like maximum velocity have
      been replaced by dynamically computed data dependent
      on kart parameters, allowing for karts having different
      characteristics.
  * Added help and about screens, added credits to track designer
  * Items were added to all tracks


## SuperTuxKart 0.1 (04. May 2006)  (not officially released)
  * Significant speedup by using a new HOT and collision algorithm --> all tracks are now playable
  * Removed all SDL dependencies, only PLIB is needed
  * Single and multi-window menu can be used
  * Code structure changes
  * Some bug fixes and small improvements
  * Added profile option to support automatic profiling


## SuperTuxKart 0.0.0 (22. Dec 2004)
  * new tracks
  * new characters and karts
  * new user-interface
  * some additional effects (skid-marks, smoke)


##TuxKart v0.4.0 (March 19th 2004)
  * Changes for compatibility with PLIB 1.8.0 and later.
  * Removed some features that were only there to support
    truly ancient graphics cards like 3Dfx Voodoo-1/2.

##TuxKart v0.3.0 (??)
  * Converted to use the new PLIB/PW library and thus
    avoid the need to link to GLUT.

##TuxKart v0.2.0 (Sept 3rd 2002)
  * Changes for compatibility with PLIB 1.6.0 and later.

##TuxKart v0.0.5 (??)
  * Changes for compatibility with PLIB 1.4.0 and later.

##TuxKart v0.0.4 (??)
  * Changes to suit rassin-frassin-Windoze-junk.
  * Steady-cam camera - courtesy of cowtan@ysbl.york.ac.uk
  * Changes for compatibility with PLIB 1.3.1 and later.
  * Added new music courtesy of Matt Thomas.

##TuxKart v0.0.3 (July 4th 2000)
  * Fixed bug in Keyboard driver when no
    joystick driver is installed.
  * More CygWin fixes.
  * Started new feature to allow you to be
    rescued from lava, etc.

##TuxKart v0.0.2 (July 2nd 2000)
  * Added ability to add new tracks without
    recompiling.
  * Can now drive using keyboard only - no joystick
    required.
  * Should compile and run under Windoze using CygWin.

##TuxKart v0.0.1 (July 1st 2000)
  * Fixed a couple of files missing in initial
    Distro.

##TuxKart v0.0.0 (June 29th 2000)
  * First CVS release.

##TuxKart (unnumbered) (April 13th 2000)
  * First hack.
