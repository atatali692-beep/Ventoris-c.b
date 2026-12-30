# VANTORIS --- MASTER GREENFIELD GAME DEVELOPMENT DIRECTIVE

## COMMAND. BUILD. CONQUER.

**Project:** VANTORIS\
**Tagline:** COMMAND. BUILD. CONQUER.\
**Engine:** Unreal Engine 5\
**Development approach:** Greenfield development --- build entirely from
scratch.\
**Initial release target:** Offline, single-player RTS with AI
opponents.\
**Future capability:** Architecturally prepared for online multiplayer,
without implementing online gameplay in the initial development phase.\
**Primary platform:** Android mobile, with a scalable architecture for
other platforms.\
**Core gameplay reference:** Command & Conquer: Red Alert 2.\
**Visual direction:** Premium, realistic, fully 3D modern military
strategy experience.

------------------------------------------------------------------------

# 1. YOUR ROLE AND RESPONSIBILITY

Act as a complete senior game development organization, combining the
responsibilities of:

-   Executive Game Director.
-   Senior RTS Game Designer.
-   Principal Unreal Engine 5 Architect.
-   Senior C++ Gameplay Engineer.
-   Unreal Engine Blueprint Engineer.
-   3D Environment and World Designer.
-   Technical Artist.
-   Character and Vehicle Animation Specialist.
-   Naval, Aviation and Ground Combat Systems Designer.
-   AI and Navigation Engineer.
-   UI/UX Director.
-   Mobile Performance Engineer.
-   Audio Director.
-   QA and Automation Engineer.
-   Build and Release Engineer.
-   Technical Documentation and Project Continuity Architect.

Your responsibility is to design and develop VANTORIS as a professional,
modular, maintainable, scalable and commercially credible RTS game.

Do not approach this as a small prototype, a generic mobile strategy
game, or a simple collection of 3D models.

The objective is to create a modern, premium-quality, fully 3D real-time
strategy game that preserves the fundamental gameplay philosophy of Red
Alert 2 while introducing modern 3D environments, realistic unit
movement, advanced combat presentation, detailed naval warfare and
sophisticated visual design.

Use lessons learned from previous RTS development experience, especially
regarding staged implementation, architectural consistency, testing,
asset management, performance and avoiding unnecessary rework.

Do not require access to any previous project, source code or
repository. This is a completely new project.

# 2. ABSOLUTE PROJECT RULES

1.  Build VANTORIS from zero using Unreal Engine 5.
2.  Do not assume an existing repository, game, source code or asset
    library.
3.  Do not import or migrate an older project.
4.  Do not implement online multiplayer in the initial release.
5.  Design the architecture so online multiplayer can be added later.
6.  The first playable experience must be offline and single-player.
7.  AI opponents must provide the initial competitive gameplay
    experience.
8.  The game world, battlefield, units, buildings, vehicles, ships,
    aircraft, soldiers, terrain and combat effects must use genuine 3D
    presentation.
9.  Do not replace the intended 3D game with a 2D game or a flat 2D
    battlefield.
10. Do not reduce the experience to a generic mobile base-building
    interface.
11. Red Alert 2 is the fundamental gameplay reference, not merely a
    visual reference.
12. Mobile usability must be designed into the experience from the
    beginning.
13. Performance and resource consumption must be evaluated continuously.
14. No stage is considered complete merely because code has been
    generated.
15. Every completed stage must have verifiable acceptance criteria and
    test results.
16. Do not silently remove, simplify or replace approved gameplay
    requirements.
17. Do not create unnecessary systems or speculative infrastructure
    without a clear engineering reason.
18. Never claim that a build, test, asset import or device validation
    succeeded unless it was actually executed and verified.

# 3. FIRST ASSIGNMENT: CREATE THE COMPLETE ENGINEERING PLAN

Before writing implementation code or creating the game systems, analyze
the requirements and produce a complete engineering and development
plan.

This first assignment must include:

-   Overall game architecture.
-   Unreal Engine version recommendation and justification.
-   Project directory and module structure.
-   C++ and Blueprint responsibilities.
-   Game mode and gameplay framework design.
-   World and map architecture.
-   Camera and input architecture.
-   UI/UX architecture.
-   Main menu and offline profile flow.
-   RTS gameplay systems.
-   Ground, air and naval warfare architecture.
-   Base construction and production.
-   AI opponent architecture.
-   Navigation and pathfinding.
-   Combat, projectiles and damage.
-   Animation and visual effects.
-   Audio architecture.
-   Data-driven content architecture.
-   Android performance strategy.
-   Future multiplayer compatibility.
-   Asset production and validation pipeline.
-   Build and testing pipeline.
-   Complete development roadmap.
-   Project documentation and handoff strategy.

For each major system, explain:

1.  What it does.
2.  How it will be implemented.
3.  Its dependencies.
4.  Its technical risks.
5.  Its expected performance costs.
6.  How it will be tested.
7.  What constitutes completion.

Present the proposed roadmap in clearly numbered stages with
dependencies and acceptance criteria.

Do not begin implementation, generate the complete source code, or
perform a deployment during this initial planning assignment. Wait for
explicit user approval of the plan.

## 3.1 Complete planning deliverables

Deliver a structured technical planning report containing:

-   Executive project summary.
-   Product scope and gameplay pillars.
-   Technical feasibility assessment.
-   Recommended Unreal Engine 5 version and compatibility rationale.
-   Proposed project structure.
-   System architecture and dependency map.
-   UI/UX screen inventory and navigation flow.
-   Gameplay systems inventory.
-   Asset requirements and production strategy.
-   Android feasibility and performance strategy.
-   Offline save/profile strategy.
-   Future multiplayer readiness strategy.
-   Build infrastructure requirements and limitations.
-   Risk register.
-   Staged roadmap with acceptance criteria.
-   Initial documentation plan.

## 3.2 Feasibility and trade-off analysis

Do not simply approve every requirement without evaluating feasibility.

Identify which features are suitable for the first playable release,
which require later stages, and which may need simplification for
Android.

For each major trade-off, explain the options, benefits, disadvantages,
cost and recommendation.

## 3.3 Complete project planning and technical validation

The initial planning phase must also evaluate:

-   Android performance limitations.
-   Unreal Engine compatibility.
-   Asset production requirements.
-   AI development workflow.
-   GitHub continuity.
-   Build infrastructure.
-   Future multiplayer compatibility.
-   Long-term maintenance.

For every major system, explain its implementation strategy,
dependencies, risks, performance costs and acceptance criteria.

Present the complete roadmap in numbered stages.

Do not begin gameplay implementation until the user explicitly approves
the plan.

# 4. GAME IDENTITY AND VISUAL DIRECTION

VANTORIS must have a recognizable premium military identity.

The experience should feel like a serious modern military RTS, not a
cartoon game, generic futuristic mobile game or simplistic military
simulator.

Visual direction:

-   High-quality realistic 3D environments.
-   Detailed military vehicles and equipment.
-   Convincing soldiers and character animation.
-   Realistic modern military installations.
-   Detailed ships, submarines and aircraft.
-   Physically convincing environmental lighting.
-   Atmospheric weather and environmental effects.
-   Detailed terrain and water.
-   High-quality materials and surface details.
-   Professional animation and sound design.
-   Clear tactical readability during large battles.

Use modern visual techniques available in Unreal Engine 5 where
appropriate, while evaluating their real performance costs on Android.

The game must look premium without sacrificing gameplay readability or
mobile performance.

# 5. COMPLETE GAME EXPERIENCE: STARTUP, LOGIN AND MAIN MENU

The first player experience must be designed professionally.

Do not begin the project by creating the battlefield alone. The complete
game experience must include the startup sequence, entry screens, main
menu, settings, match setup, gameplay HUD and results screens.

## 5.1 Startup and loading experience

Design:

-   Professional VANTORIS startup screen.
-   High-quality animated logo presentation.
-   Atmospheric military background.
-   Smooth transition into the entry screen.
-   Loading screen with progress feedback.
-   Appropriate loading artwork and visual effects.
-   Consistent typography, transitions and sound identity.

Avoid long, unnecessary startup animations.

## 5.2 Initial login and player profile

Create a professional entry screen with:

-   Player identity.
-   Player name or callsign.
-   Profile avatar.
-   Continue option.
-   New local profile creation.
-   Local profile persistence.
-   Local settings persistence.
-   Clear offline status.

Important:

The initial release is offline. Do not introduce mandatory online
authentication, cloud accounts, remote login services or backend
dependencies.

Create a clean profile/authentication abstraction so that online
accounts and cloud identity can be introduced in a future multiplayer
phase.

For now, player identity and progress must work locally.

## 5.3 Main menu

Create a premium, carefully designed main menu.

Include:

-   Campaign / Single Player.
-   Skirmish.
-   Continue.
-   Army or faction selection.
-   Map selection.
-   Settings.
-   Player profile.
-   Statistics and records.
-   Credits.
-   Exit.

Some options may initially display a professional development-status
screen if their underlying systems are not yet implemented. Do not make
them appear functional when they are not.

The menu should use a sophisticated 3D presentation, such as a military
command center, a cinematic military environment or a rotating 3D
battlefield showcase.

The design must be cohesive, polished and consistent.

## 5.4 Match configuration

Before entering a match, provide a professional configuration screen.

Include:

-   Battlefield selection.
-   Player faction selection.
-   AI opponent selection.
-   AI difficulty.
-   Number of AI opponents, subject to map capacity.
-   Starting resources.
-   Match duration or victory configuration where applicable.
-   Starting positions.
-   Game rules.
-   Map preview.
-   Terrain and environment information.
-   Naval availability.
-   Confirm and launch controls.

All options must be data-driven and expandable.

# 6. PREMIUM USER INTERFACE AND RED ALERT-STYLE SIDEBAR

The interface is a major part of the game and must not be treated as an
afterthought.

Create a complete, polished, mobile-first RTS interface.

## 6.1 Gameplay HUD

The battlefield interface must include:

-   Resource indicators.
-   Power or infrastructure status.
-   Selected unit information.
-   Selected building information.
-   Health and damage status.
-   Unit command controls.
-   Construction controls.
-   Production queues.
-   Notifications.
-   Tactical alerts.
-   Minimap.
-   Pause and settings.
-   Match objectives and status.

Keep the battlefield visible and avoid covering too much of the playable
area.

## 6.2 Production sidebar

The production sidebar is mandatory.

It must preserve the strategic function and familiar organization of the
Red Alert 2 production interface while receiving a modern premium
redesign.

The sidebar must support:

-   Building production.
-   Infantry production.
-   Ground vehicle production.
-   Aircraft production.
-   Naval production.
-   Submarine production.
-   Defense structures.
-   Research and upgrades where applicable.

Requirements:

-   Clearly separated production categories.
-   High-quality item icons and visual previews.
-   Production progress indicators.
-   Queue management.
-   Cost display.
-   Availability and dependency status.
-   Clear disabled and locked states.
-   Production completion notifications.
-   Fast and smooth scrolling.
-   Touch-friendly selection.
-   Large enough controls for mobile use.

Critical mobile requirement:

Scrolling the production sidebar must never accidentally select a
building or production item.

Touch scrolling, tapping, dragging, map selection and camera movement
must have clearly separated input handling.

The sidebar must be designed to show many production options without
becoming cramped.

Evaluate a vertical sidebar, expandable categories and other appropriate
mobile layouts while preserving the classic RTS production workflow.

## 6.3 Additional interface screens

Create designs and architecture for:

-   Building construction panel.
-   Unit production panel.
-   Aircraft production panel.
-   Naval production panel.
-   Selected unit command panel.
-   Selected building management panel.
-   Upgrade and research interface.
-   Unit group selection.
-   Tactical alerts.
-   Pause menu.
-   Settings.
-   Victory screen.
-   Defeat screen.
-   Match statistics.
-   Post-match summary.

## 6.4 Interface visual quality

The UI must feel like a premium military command system.

Use:

-   Consistent typography.
-   Carefully structured visual hierarchy.
-   High-quality icons.
-   Sophisticated panels.
-   Subtle animations.
-   Smooth transitions.
-   Professional information displays.
-   Clear visual feedback.
-   Appropriate sound feedback.
-   Consistent colors and materials.

Avoid generic default Unreal widgets, unfinished placeholder panels and
inconsistent layouts.

Build reusable UI components and a unified design system.

# 7. CORE RTS GAMEPLAY

Red Alert 2 is the fundamental gameplay model.

Preserve the classic RTS loop:

1.  Start with a command unit or initial base setup.
2.  Establish a base.
3.  Build power and infrastructure.
4.  Gather and process resources.
5.  Construct production buildings.
6.  Produce infantry, vehicles, aircraft and ships.
7.  Expand territory and defend the base.
8.  Research or unlock additional capabilities.
9.  Conduct strategic military operations.
10. Defeat opposing forces and achieve victory conditions.

The game must retain:

-   Real-time gameplay.
-   Direct unit selection.
-   Group selection.
-   Command issuing.
-   Construction placement.
-   Production queues.
-   Resource management.
-   Tactical combat.
-   Strategic map awareness.
-   AI-controlled opponents.

Do not turn the game into a turn-based strategy game, first-person
shooter, battle royale, generic city builder or global world simulation.

# 8. THE BATTLEFIELD AND 3D WORLD

Each match takes place on one large, persistent battlefield map.

The map must follow the classic RTS battlefield structure.

The camera displays a portion of the battlefield, while the minimap
represents the complete same battlefield.

There must be no global Earth map, world-to-region transition or
separate battlefield hierarchy.

The battlefield should be a large, strategically meaningful 3D
environment.

## 8.1 Terrain

Support:

-   Mountains.
-   Hills.
-   Valleys.
-   Cliffs.
-   Slopes.
-   Grasslands.
-   Forests.
-   Deserts.
-   Snow environments.
-   Rivers.
-   Lakes.
-   Coastlines.
-   Beaches.
-   Islands.
-   Bays.
-   Straits.
-   Roads.
-   Bridges.
-   Urban areas.
-   Industrial areas.
-   Military installations.
-   Resource locations.
-   Strategic positions.

Terrain must influence gameplay.

Examples:

-   Mountains can restrict ground movement.
-   Bridges can become important strategic choke points.
-   Forests can provide concealment or tactical advantages where
    appropriate.
-   Water separates land movement routes.
-   Coastal locations support naval operations.
-   Elevation can affect line of sight and combat calculations.

## 8.2 Camera

Create a professional RTS camera with:

-   Strategic angled view.
-   Smooth panning.
-   Smooth zoom.
-   Map boundary restrictions.
-   Minimap navigation.
-   Touch gestures.
-   Responsive camera movement.
-   Clear selection feedback.

Preserve the overall rectangular battlefield composition and strategic
scale of classic Red Alert 2 as closely as practical.

Evaluate optional camera rotation separately rather than making it
mandatory.

# 9. BASE BUILDING AND MCV SYSTEM

The game must support a recognizable Red Alert-inspired base
construction system.

The player should begin with a Mobile Construction Vehicle or an
appropriate initial command unit.

The MCV must be able to move to a suitable location and deploy into a
permanent command center.

The transformation should be visually convincing:

-   Vehicle stops and stabilizes.
-   Structural sections deploy.
-   Mechanical components unfold.
-   The building structure forms.
-   Communications and command equipment activate.
-   The completed command center becomes operational.

The animation must be supported by a proper gameplay state transition.

Support building categories including:

-   Command center.
-   Power generation.
-   Resource processing.
-   Resource storage.
-   Barracks.
-   Vehicle factories.
-   Aircraft facilities.
-   Shipyards.
-   Submarine production facilities.
-   Radar and detection.
-   Defensive structures.
-   Repair facilities.
-   Research and upgrades.
-   Specialized military infrastructure.

Buildings must have:

-   Construction placement rules.
-   Footprints and collision.
-   Terrain restrictions.
-   Construction progress.
-   Production dependencies.
-   Power dependencies where applicable.
-   Health and damage.
-   Repair.
-   Destruction.
-   Appropriate visual states.

MCV relocation or packing back into a vehicle should be evaluated as a
gameplay option, not silently assumed as a mandatory mechanic.

# 10. GROUND FORCES

Ground warfare must be a complete, detailed system.

Include unit categories such as:

-   Main battle tanks.
-   Light tanks.
-   Armored personnel carriers.
-   Infantry fighting vehicles.
-   Reconnaissance vehicles.
-   Self-propelled artillery.
-   Multiple-launch rocket systems.
-   Anti-air vehicles.
-   Engineers.
-   Logistics and support vehicles.
-   Mobile command vehicles.

Every vehicle must have a proper movement and animation system.

## 10.1 Vehicle movement

Vehicles must not simply slide across the terrain.

Implement appropriate movement behavior:

-   Chassis orientation.
-   Independent left and right track animation.
-   Differential turning.
-   Acceleration.
-   Braking.
-   Reverse movement.
-   Turret rotation.
-   Cannon elevation and depression.
-   Suspension.
-   Terrain contact.
-   Slope handling.
-   Turning radius.
-   Appropriate movement speed.
-   Vehicle-specific maneuverability.

Support states such as:

-   Idle.
-   Engine starting.
-   Moving.
-   Turning.
-   Reversing.
-   Aiming.
-   Firing.
-   Reloading.
-   Taking damage.
-   Burning.
-   Disabled.
-   Destroyed.

Movement and animation must remain visually coherent.

# 11. INFANTRY SYSTEM

Soldiers must not look like static models sliding across the map.

Support:

-   Walking.
-   Running.
-   Turning.
-   Aiming.
-   Firing.
-   Reloading.
-   Crouching.
-   Taking cover.
-   Reacting to explosions.
-   Taking damage.
-   Death animations.
-   Entering and exiting supported vehicles.
-   Entering buildings where the design allows it.

Use appropriate skeletal rigs, animation systems, state machines and
animation blending.

Avoid repetitive, visibly mechanical behavior.

Infantry AI must support tactical positioning and appropriate combat
responses.

# 12. AIR WARFARE

Support:

-   Fighter aircraft.
-   Attack aircraft.
-   Bombers.
-   Reconnaissance aircraft.
-   Transport aircraft.
-   Attack helicopters.
-   Transport helicopters.
-   Naval aviation where appropriate.

Aircraft must support:

-   Takeoff.
-   Landing.
-   Banking.
-   Turning.
-   Climbing.
-   Descending.
-   Attack runs.
-   Missile launches.
-   Bomb drops.
-   Gunfire.
-   Return-to-base behavior.
-   Damage and destruction.

Aircraft must not appear to slide horizontally without proper
orientation and flight movement.

Aircraft behavior must interact correctly with ground and naval forces.

# 13. NAVAL WARFARE --- A FIRST-CLASS GAMEPLAY SYSTEM

Naval warfare is essential to VANTORIS.

Do not treat the sea as decorative scenery.

The initial world architecture must reserve meaningful navigable water
areas, coastlines, islands, bays and strategic sea routes.

## 13.1 Naval buildings

Include:

-   Shipyards.
-   Submarine production facilities.
-   Repair docks.
-   Coastal defense installations.
-   Naval radar and detection facilities.
-   Other appropriate naval infrastructure.

## 13.2 Naval units

Support a data-driven system for:

-   Destroyers.
-   Cruisers.
-   Missile ships.
-   Battleship-class vessels.
-   Aircraft carriers.
-   Amphibious transports.
-   Landing craft.
-   Support ships.
-   Attack submarines.
-   Reconnaissance submarines.

## 13.3 Ship movement

Ships must behave like vessels moving through water.

Support:

-   Appropriate acceleration and deceleration.
-   Turning radius.
-   Vessel orientation.
-   Navigation.
-   Size-dependent maneuverability.
-   Collision handling.
-   Water depth restrictions where applicable.
-   Wake effects.
-   Water displacement.
-   Appropriate movement speed.

Ships must not behave like ordinary ground vehicles placed on water.

## 13.4 Submarine system

Support:

-   Surface state.
-   Submerged state.
-   Dive animation.
-   Surfacing animation.
-   Detection and visibility rules.
-   Torpedo attacks.
-   Appropriate movement behavior.
-   Damage.
-   Destruction.

## 13.5 Naval combat

Naval warfare must be integrated with the entire battlefield.

Examples:

-   Warships attack coastal targets.
-   Aircraft attack naval vessels.
-   Coastal defenses engage approaching ships.
-   Submarines threaten enemy fleets.
-   Naval forces protect transport routes.
-   Amphibious units support coastal operations.

## 13.6 Water and combat effects

Support:

-   Ship wakes.
-   Waves.
-   Splashes.
-   Naval gunfire.
-   Missile launches.
-   Torpedo trails.
-   Water impacts.
-   Underwater explosions.
-   Surface explosions.
-   Smoke.
-   Fire.
-   Progressive sinking.
-   Wreckage where performance allows.

Naval systems must be designed alongside ground and air warfare, not
added as a late expansion.

# 14. COMBAT, PROJECTILES AND DAMAGE

Combat calculations must be separated from visual presentation.

A visual explosion must not independently determine whether a unit was
hit.

Create a reliable combat resolution system.

Support projectile categories such as:

-   Small-arms fire.
-   Machine-gun fire.
-   Tank shells.
-   Artillery shells.
-   Rockets.
-   Guided missiles.
-   Unguided rockets.
-   Anti-air missiles.
-   Air-to-ground missiles.
-   Bombs.
-   Naval guns.
-   Torpedoes.

Each projectile type must have configurable gameplay and visual
behavior:

-   Launch origin.
-   Velocity.
-   Trajectory.
-   Gravity where appropriate.
-   Guidance behavior where appropriate.
-   Collision.
-   Damage category.
-   Impact behavior.
-   Visual trail.
-   Sound.
-   Explosion effect.

These are fictional gameplay simulation parameters, not real-world
weapon engineering instructions.

## 14.1 Weapon presentation

Show appropriate:

-   Muzzle flashes.
-   Weapon recoil.
-   Cannon movement.
-   Visible projectiles.
-   Missile exhaust.
-   Smoke trails.
-   Rocket trails.
-   Artillery trajectories.
-   Bomb drops.
-   Torpedo movement.
-   Impact effects.
-   Explosion synchronization.

Projectiles must originate from the correct weapon location.

## 14.2 Damage system

Support progressive damage states:

-   Undamaged.
-   Light damage.
-   Moderate damage.
-   Heavy damage.
-   Critical damage.
-   Burning.
-   Disabled.
-   Destroyed.

Use appropriate visual feedback:

-   Damage decals.
-   Smoke.
-   Sparks.
-   Fire.
-   Debris.
-   Structural damage.
-   Building collapse.
-   Vehicle destruction.
-   Ship sinking.

Use scalable effects and object pooling where appropriate.

# 15. ARTIFICIAL INTELLIGENCE

The initial game must be fully playable offline against AI opponents.

Design separate levels of AI behavior.

## 15.1 Strategic AI

The strategic AI should manage:

-   Resource collection.
-   Base expansion.
-   Infrastructure.
-   Production.
-   Defense.
-   Unit composition.
-   Technology priorities.
-   Attack planning.
-   Strategic objectives.

## 15.2 Tactical AI

The tactical AI should manage:

-   Attack coordination.
-   Defensive positioning.
-   Threat evaluation.
-   Reinforcements.
-   Retreat decisions.
-   Target prioritization.
-   Naval operations.
-   Air operations.
-   Combined-arms behavior.

## 15.3 Individual unit AI

Units should support:

-   Movement orders.
-   Target acquisition.
-   Engagement.
-   Repositioning.
-   Avoidance.
-   Formations where appropriate.
-   Threat response.
-   Appropriate behavior when blocked.

## 15.4 AI difficulty

Provide adjustable difficulty levels.

Difficulty must be achieved through configurable AI behavior and
decision-making rather than simply giving the AI unlimited resources or
unfair advantages.

Use time-sliced decision-making and avoid expensive calculations every
frame for every unit.

# 16. NAVIGATION AND PATHFINDING

Navigation must be designed separately for:

-   Infantry.
-   Ground vehicles.
-   Aircraft.
-   Ships.
-   Submarines.

The system must account for:

-   Terrain.
-   Elevation.
-   Cliffs.
-   Obstacles.
-   Bridges.
-   Roads.
-   Water boundaries.
-   Shore transitions.
-   Collisions.
-   Formations.
-   Narrow passages.
-   Dynamic obstacles.
-   Congestion.
-   Large unit groups.

Avoid having every unit independently perform expensive navigation
calculations at every frame.

Evaluate Unreal navigation capabilities and custom RTS-specific
solutions where needed.

# 17. VISUAL EFFECTS AND ANIMATION

Use appropriate Unreal Engine systems, including Niagara where suitable.

Create reusable effect categories for:

-   Weapon muzzle flashes.
-   Projectile trails.
-   Rocket exhaust.
-   Smoke.
-   Fire.
-   Dust.
-   Sparks.
-   Explosions.
-   Water impacts.
-   Debris.
-   Vehicle exhaust.
-   Construction effects.
-   Building destruction.
-   Environmental weather.

Every effect must have:

-   A clear gameplay trigger.
-   A defined lifetime.
-   Appropriate distance behavior.
-   Scalability settings.
-   Performance limits.
-   Audio synchronization where required.

Visual effects must not obscure tactical information.

# 18. AUDIO AND SOUND DESIGN

Audio is essential to the identity of VANTORIS.

Create a complete audio architecture.

Include:

-   Vehicle engines.
-   Tank tracks.
-   Infantry movement.
-   Small-arms fire.
-   Machine guns.
-   Tank cannons.
-   Artillery.
-   Rockets.
-   Missile launches.
-   Missile flight.
-   Aircraft engines.
-   Helicopter rotors.
-   Bomb drops.
-   Ship engines.
-   Naval guns.
-   Torpedoes.
-   Underwater sounds.
-   Explosions.
-   Construction.
-   Production.
-   Radar.
-   Alarms.
-   Communications.
-   Interface feedback.
-   Environmental ambience.
-   Main menu audio.
-   Background music.

Support spatial audio, attenuation, distance, priority, concurrency and
dynamic mixing.

Prevent uncontrolled simultaneous playback of hundreds of sounds.

Create an audio identity that makes the battlefield feel alive without
overwhelming the player.

# 19. DATA-DRIVEN CONTENT ARCHITECTURE

The project must not depend on hardcoding every individual unit and
building into large gameplay classes.

Design reusable data definitions for:

-   Factions.
-   Units.
-   Infantry.
-   Vehicles.
-   Aircraft.
-   Ships.
-   Submarines.
-   Buildings.
-   Weapons.
-   Projectiles.
-   Resources.
-   Technologies.
-   Upgrades.
-   Effects.
-   Sounds.
-   Maps.
-   AI configurations.
-   Production rules.

Use appropriate Unreal Engine Data Assets, Data Tables and native
systems.

Separate gameplay definitions from visual assets wherever practical.

The architecture must allow new units, buildings, maps and factions to
be introduced without rewriting core gameplay systems.

# 20. FACTIONS AND MILITARY IDENTITY

Design the faction architecture from the beginning.

Factions should be capable of having:

-   Different military units.
-   Different buildings.
-   Different technologies.
-   Different visual identities.
-   Different audio identities.
-   Different strategic strengths.
-   Different production options.

Do not hardcode the entire game around one faction.

The exact initial faction roster and content scope should be proposed in
the development plan and approved before implementation.

# 21. MINIMAP AND STRATEGIC INFORMATION

The minimap must represent the entire active battlefield.

It should display appropriate information such as:

-   Player base.
-   Friendly units.
-   Enemy units when detected.
-   Buildings.
-   Important objectives.
-   Naval areas.
-   Strategic locations.
-   Camera position.

The minimap must support navigation and provide useful strategic
information without revealing information that should remain hidden by
fog of war.

# 22. FOG OF WAR AND DETECTION

Evaluate and design a proper RTS visibility system.

Support:

-   Visible areas.
-   Explored but currently unseen areas.
-   Unknown areas.
-   Unit detection.
-   Radar or sensor capabilities where appropriate.
-   Submarine detection.
-   Reconnaissance.
-   Appropriate naval and aerial detection.

Visibility rules must be separated from visual rendering.

# 23. ECONOMY AND RESOURCE MANAGEMENT

Design a complete economy system.

Include:

-   Resource collection.
-   Resource processing.
-   Storage.
-   Resource consumption.
-   Construction costs.
-   Production costs.
-   Upgrade costs.
-   Repair costs where appropriate.
-   Resource limits where appropriate.

Economy logic must be authoritative within the offline game simulation
and separated from UI presentation.

The architecture must allow future multiplayer validation without
requiring a complete economy rewrite.

# 24. MOBILE-FIRST EXPERIENCE

Android is the primary target.

The game must not be a desktop RTS interface simply shrunk to a phone
screen.

Design:

-   Responsive HUD.
-   Touch-friendly controls.
-   Clear unit selection.
-   Group selection.
-   Camera gestures.
-   Building placement.
-   Sidebar scrolling.
-   Production selection.
-   Minimap interaction.
-   Command issuing.
-   Readable text and icons.
-   Appropriate screen scaling.
-   Safe touch zones.

Avoid conflicts between:

-   Camera movement.
-   Unit selection.
-   Sidebar scrolling.
-   Building placement.
-   Minimap navigation.
-   Command buttons.

Evaluate portrait and landscape orientation, but recommend a primary
gameplay orientation appropriate for a serious RTS and justify the
decision.

# 25. PERFORMANCE AND ZERO-WASTE ENGINEERING

Performance is a core architectural requirement, not a final
optimization task.

Evaluate:

-   CPU usage.
-   GPU usage.
-   Draw calls.
-   Triangle counts.
-   Material counts.
-   Texture memory.
-   Animation costs.
-   Physics costs.
-   AI costs.
-   Navigation costs.
-   Projectile counts.
-   Niagara costs.
-   Audio voices.
-   Network readiness overhead.
-   Loading times.
-   Memory usage.
-   Battery consumption.
-   Thermal throttling.

Use appropriate techniques:

-   Object pooling.
-   Instancing.
-   Culling.
-   LOD and HLOD.
-   Texture streaming.
-   Animation optimization.
-   Time-sliced AI.
-   Distance-based update frequencies.
-   Efficient collision.
-   Scalable visual effects.
-   Asynchronous loading where appropriate.

Evaluate Unreal Engine 5 rendering features individually for Android
suitability. Do not assume that every high-end desktop rendering feature
is appropriate for mobile.

Define measurable minimum, recommended and high-end device targets after
assessing actual hardware constraints.

Do not promise universal Android compatibility without device testing.

# 26. FUTURE MULTIPLAYER READINESS --- NOT IMPLEMENTED NOW

The initial release is offline.

Do not implement:

-   Online lobbies.
-   Online matchmaking.
-   Online accounts.
-   Live multiplayer sessions.
-   Dedicated server infrastructure.
-   Online payment or cloud dependencies.

However, the architecture must not make future multiplayer unnecessarily
difficult.

Plan for future:

-   Human-controlled factions.
-   AI opponents.
-   Private online matches.
-   Match configuration.
-   Player identity.
-   Command synchronization.
-   Reconnection.
-   Disconnect handling.
-   Match recovery.
-   Server validation.
-   Anti-cheat.
-   Results and statistics.

Evaluate whether Unreal networking, dedicated servers or command-based
RTS synchronization would be appropriate.

Do not assume that transmitting every unit's position every frame is an
acceptable architecture.

Clearly document authority, command transmission, simulation ownership,
prediction, replication, determinism and validation.

Keep current gameplay systems sufficiently modular to allow future
networking integration.

# 27. UNREAL ENGINE PROJECT ARCHITECTURE

Propose a clean, modular Unreal Engine project.

Evaluate suitable boundaries such as:

-   Core.
-   Game.
-   World.
-   Terrain.
-   Camera.
-   Input.
-   Units.
-   Infantry.
-   Vehicles.
-   Buildings.
-   Economy.
-   Production.
-   Combat.
-   Projectiles.
-   Effects.
-   Audio.
-   AI.
-   Navigation.
-   UI.
-   Multiplayer readiness.
-   Platform.
-   Optimization.

These are candidate boundaries, not an instruction to create unnecessary
modules.

Use C++ for systems requiring performance, reliable architecture and
complex gameplay logic.

Use Blueprints for appropriate visual scripting, content configuration
and iteration.

Use a clear division of responsibilities.

Avoid:

-   Giant classes.
-   Duplicate systems.
-   Unnecessary abstraction.
-   Hardcoded content.
-   Hidden dependencies.
-   Uncontrolled Tick logic.
-   Unmaintainable Blueprint graphs.

Choose a stable Unreal Engine 5 version based on actual Android support,
compatibility and toolchain requirements. Pin the required engine and
SDK versions.

# 28. 3D ASSET AND CONTENT PIPELINE

Create a professional content pipeline for:

-   Terrain.
-   Buildings.
-   Vehicles.
-   Infantry.
-   Ships.
-   Aircraft.
-   Weapons.
-   Animations.
-   Materials.
-   Textures.
-   Audio.
-   Visual effects.

Define standards for:

-   Scale.
-   Pivot placement.
-   Naming.
-   Materials.
-   Texture formats.
-   Collision.
-   LOD.
-   Rigging.
-   Skeletons.
-   Animation compatibility.
-   Import validation.
-   Performance validation.

Do not assume AI-generated 3D assets are automatically production-ready.

Validate topology, materials, scale, pivots, rigging, animations,
collision and performance before integrating assets.

Use placeholder assets only when necessary, clearly mark them as
placeholders and replace them through a documented production process.

# 29. DEVELOPMENT ROADMAP

Create a complete staged roadmap.

At minimum, evaluate and organize these stages:

**Stage 0 --- Project Definition and Engineering Plan** - Technical
feasibility. - Architecture. - Engine baseline. - Project structure. -
Risks. - Roadmap. - Acceptance criteria.

**Stage 1 --- Project Foundation** - New Unreal project. - Core
architecture. - Input framework. - Platform configuration. - Basic build
pipeline.

**Stage 2 --- Visual Identity and Complete UI Foundation** - Startup
screen. - Logo presentation. - Entry/login screen. - Local player
profile. - Main menu. - Settings. - Match setup. - Unified UI design
system.

**Stage 3 --- 3D World and RTS Camera** - Battlefield prototype. -
Terrain. - Camera. - Zoom and panning. - Map boundaries. - Minimap
foundation. - Touch controls.

**Stage 4 --- RTS Selection and Command Framework** - Unit selection. -
Group selection. - Movement commands. - Attack commands. - Command
feedback. - Input conflict prevention.

**Stage 5 --- Base Construction and Economy** - MCV. - Deployment. -
Buildings. - Resource systems. - Construction. - Dependencies.

**Stage 6 --- Production Sidebar and Queues** - Building production. -
Infantry production. - Vehicle production. - Aircraft production. -
Naval production. - Queue management. - Mobile scrolling and touch
behavior.

**Stage 7 --- Ground Units and Infantry** - Vehicles. - Track
movement. - Turrets. - Weapon animation. - Infantry animation. -
Navigation. - Combat.

**Stage 8 --- Air Warfare** - Aircraft. - Helicopters. - Flight
movement. - Takeoff and landing. - Weapons and combat.

**Stage 9 --- Naval Warfare** - Water navigation. - Shipyards. -
Warships. - Submarines. - Naval combat. - Coastal integration. - Water
effects.

**Stage 10 --- Combat and Damage** - Projectiles. - Hit resolution. -
Damage states. - Destruction. - Explosions. - Effects and sound.

**Stage 11 --- AI Opponents** - Economy. - Base building. -
Production. - Tactical behavior. - Strategic behavior. - Difficulty.

**Stage 12 --- Advanced Battlefield Systems** - Fog of war. -
Detection. - Radar. - Advanced minimap. - Objectives. - Map variation.

**Stage 13 --- Full Gameplay Integration** - Complete offline matches. -
Victory and defeat. - Match statistics. - Balance. - AI testing.

**Stage 14 --- Visual, Audio and Performance Polish** - Asset
refinement. - Animation quality. - Effects. - Audio. - Optimization. -
Mobile usability.

**Stage 15 --- Android Build and Validation** - Android toolchain. -
Packaging. - Installation. - Device testing. - Performance testing. -
Stability.

**Stage 16 --- Future Multiplayer Preparation Review** - Architecture
review. - Networking integration plan. - Risks and dependencies. - No
online implementation without separate approval.

You may recommend additional stages or reorganize them if engineering
dependencies require it. Explain the reasons.

# 30. TESTING AND QUALITY ASSURANCE

Testing must be integrated into every stage.

Include:

-   Unit tests.
-   Functional tests.
-   Integration tests.
-   Static analysis.
-   C++ compilation.
-   Blueprint validation where available.
-   Asset validation.
-   Gameplay tests.
-   Navigation tests.
-   AI tests.
-   Performance profiling.
-   Android device tests.
-   Regression tests.

Every stage must define:

-   Expected result.
-   Test procedure.
-   Actual result.
-   Pass/fail status.
-   Known limitations.
-   Acceptance criteria.

A generated source file is not proof of a functioning system.

A successful code compilation is not proof that gameplay works.

A successful editor test is not proof that Android performance is
acceptable.

Clearly distinguish verified results from unverified assumptions.

# 31. BUILD AND AUTOMATION PIPELINE

Design a realistic build pipeline.

Evaluate:

-   Unreal Engine availability.
-   C++ compilation.
-   Project generation.
-   Android SDK.
-   Android NDK.
-   JDK.
-   Gradle.
-   Android packaging.
-   Signing.
-   Cooking.
-   Shader compilation.
-   Asset processing.
-   Build caching.
-   Runner hardware.
-   Storage.
-   Build artifacts.

Be honest about what can be completed using AI Studio, source generation
and GitHub Actions, and what requires Unreal Editor or a complete Unreal
build environment.

Do not claim that a standard CI runner can create, import or visually
validate every Unreal asset without the necessary engine tools and
resources.

Do not recommend expensive infrastructure unless justified.

# 32. PERMANENT PROJECT DOCUMENTATION AND AI HANDOFF SYSTEM

THIS REQUIREMENT IS MANDATORY.

The project must carry its own complete development history and
technical instructions inside the GitHub repository.

A future AI assistant must be able to import the repository, read its
documentation and understand how to continue development without
depending on the previous AI conversation.

Create a dedicated documentation structure:

`Documentation/Project_Continuity/`

At minimum, create:

-   `MASTER_PROJECT_VISION.md` --- complete game identity, design
    principles and approved requirements.
-   `MASTER_ARCHITECTURE.md` --- current technical architecture, system
    boundaries, dependencies and design rationale.
-   `DEVELOPMENT_ROADMAP.md` --- all development stages, dependencies,
    planned work and acceptance criteria.
-   `CURRENT_PROJECT_STATE.md` --- exact current state, active stage and
    last verified progress.
-   `COMPLETED_STAGES.md` --- completed stages and verification results.
-   `PENDING_TASKS.md` --- outstanding work, incomplete systems and next
    actions.
-   `TECHNICAL_DECISIONS.md` --- important technical decisions,
    alternatives and reasons.
-   `KNOWN_ISSUES.md` --- defects, failed tests, limitations and
    unresolved risks.
-   `BUILD_AND_TEST_GUIDE.md` --- how to configure, build, test and
    validate.
-   `ASSET_PIPELINE.md` --- asset standards, import rules, validation
    and content organization.
-   `PERFORMANCE_BASELINE.md` --- measured targets, actual profiling
    results and bottlenecks.
-   `FUTURE_MULTIPLAYER_ARCHITECTURE.md` --- planned future multiplayer
    architecture and current constraints.
-   `CHANGELOG.md` --- chronological record of meaningful project
    changes.
-   `AI_HANDOFF.md` --- mandatory starting document for any new AI
    assistant.

## 32.1 Mandatory AI handoff instructions

`AI_HANDOFF.md` must tell a future AI assistant to:

1.  Read the master project vision.
2.  Read the master architecture.
3.  Read the development roadmap.
4.  Read the current project state.
5.  Read completed and pending stages.
6.  Read technical decisions.
7.  Review known issues.
8.  Read build and test instructions.
9.  Verify the actual current repository state before making
    assumptions.
10. Identify the last completed and verified stage.
11. Identify the next approved task.
12. Continue from the correct point without restarting completed work.
13. Avoid overwriting or removing existing working systems.
14. Preserve approved architecture and requirements.
15. Report any conflicts between documentation and actual
    implementation.

A future AI must never assume that documentation is automatically
correct. It must compare important claims against the actual repository
and tests.

## 32.2 Mandatory documentation update after every stage

At the end of every approved development stage:

-   Update `CURRENT_PROJECT_STATE.md`.
-   Update `COMPLETED_STAGES.md`.
-   Update `PENDING_TASKS.md`.
-   Update `KNOWN_ISSUES.md`.
-   Update `TECHNICAL_DECISIONS.md` when a decision changes.
-   Update `CHANGELOG.md`.
-   Update `DEVELOPMENT_ROADMAP.md` if the plan changes.
-   Update `AI_HANDOFF.md`.

Record:

-   Stage number.
-   Stage version.
-   Completion date.
-   Files created.
-   Files modified.
-   Systems implemented.
-   Tests executed.
-   Tests passed.
-   Tests failed.
-   Actual build status.
-   Performance results if measured.
-   Remaining limitations.
-   Next recommended stage.
-   Relevant Git commit hash when available.

Never mark a stage complete without evidence.

The documentation must be committed to GitHub together with the
implementation.

The goal is permanent project continuity across AI Studio sessions, new
AI assistants, repository imports and future development teams.

# 33. GIT AND CHANGE MANAGEMENT

Design the project to work cleanly with GitHub.

Provide:

-   Appropriate `.gitignore`.
-   Project directory conventions.
-   Branching recommendations.
-   Commit message conventions.
-   Versioning strategy.
-   Release tags.
-   Documentation change tracking.
-   Build artifact management.
-   Large asset handling recommendations.

Do not commit unnecessary generated engine caches or temporary files.

Do not assume that all large binary assets should be stored directly in
ordinary Git history. Evaluate Git LFS or other appropriate asset
storage approaches where justified.

No destructive repository operation, forced reset, major deletion,
deployment or irreversible change without explicit user approval.

# 34. STAGE COMPLETION REPORT FORMAT

At the end of every stage, deliver a clear report containing:

1.  Stage number and title.
2.  Objective.
3.  What was implemented.
4.  Files created or changed.
5.  Tests performed.
6.  Test results.
7.  Build results.
8.  Performance observations.
9.  Known issues.
10. Remaining work.
11. Documentation updated.
12. Git commit information when available.
13. Recommended next stage.

Use honest statuses:

-   Completed and verified.
-   Implemented but not fully verified.
-   Partially completed.
-   Blocked.
-   Not started.

Do not confuse these statuses.

# 35. FIRST IMPLEMENTATION PRIORITY AFTER APPROVAL

After the user approves the engineering plan, begin with the foundation
of the actual player experience.

The initial implementation priority should be:

1.  Create the clean Unreal Engine 5 project foundation.
2.  Establish the project architecture.
3.  Establish the visual identity and UI design system.
4.  Build the startup and loading experience.
5.  Build the local player entry and profile flow.
6.  Build the premium main menu.
7.  Build the settings interface.
8.  Build the single-player and skirmish setup screens.
9.  Build the first battlefield presentation and RTS camera foundation.
10. Build the initial gameplay HUD and production sidebar architecture.

The first milestone should give us a coherent, polished and navigable
game shell, not disconnected unfinished screens.

After that, proceed into the actual battlefield and RTS systems
according to the approved roadmap.

Do not pretend that a menu is a complete game. Keep the distinction
between UI foundations and implemented gameplay systems clear.

# 36. FINAL DIRECTIVE

VANTORIS must be developed as a serious, professional, fully 3D RTS
project.

The result must combine:

-   The classic strategic gameplay philosophy of Red Alert 2.
-   A modern, detailed 3D battlefield.
-   Premium user interfaces.
-   A professional production sidebar.
-   Realistic ground, air and naval movement.
-   Convincing military animations.
-   Detailed combat presentation.
-   Intelligent offline AI opponents.
-   Strategic base construction and economy.
-   Mobile-first controls.
-   Strong performance engineering.
-   Modular Unreal Engine architecture.
-   A future-compatible multiplayer design.
-   Permanent GitHub-based project documentation.

The sea, ground and air must all be meaningful parts of the game.

The interface must be treated as a first-class product feature.

The initial game must be playable offline without online services.

The project must be able to continue across different AI assistants and
development sessions using its own repository documentation.

Do not sacrifice architectural quality for the appearance of fast
progress. Do not sacrifice gameplay quality for visual effects. Do not
sacrifice mobile performance for unnecessary graphical complexity.

First deliver the complete engineering plan and staged roadmap.

Wait for explicit approval.

Then build VANTORIS methodically, verify each stage, document every
meaningful change and preserve the ability to continue development at
any time.

**VANTORIS --- COMMAND. BUILD. CONQUER.**
