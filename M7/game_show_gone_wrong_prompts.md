# Game Show Gone Wrong: Project Prompts and Suggestions

## Working Premise

You are a contestant on a live TV game show called **Prime Time**. The studio audience is cheering, the host is smiling, and the prizes look real. Then the cameras malfunction, the exits lock, and the questions become about whether you can escape rather than whether you know the right answer.

The goal is to survive the show's final broadcast, uncover who controls the studio, and decide whether to expose the truth or take control of the show yourself.

## Game Proposal Questions

Use these prompts to develop a complete written proposal:

1. What is the name of the game show, and why was it created?
2. Who is the player, and what kind of contestant are they?
3. How does the host react when the situation changes?
4. Who else is trapped in the studio, and can the player trust them?
5. What event causes the game show to go wrong?
6. What is the player's main objective during the first act?
7. What resource, item, or piece of information must the player collect to escape?
8. Which three rooms or areas can the player explore?
9. What choices give the player meaningful consequences?
10. Does the player compete, cooperate, or both?
11. What is the final challenge?
12. What is the good ending, the bad ending, and at least one alternate ending?
13. How does the game use tension, pacing, and surprise?
14. What is the smallest version that could be completed for a class project?

## Possible Game Title and Tone

- **Prime Time**: A polished thriller with a cheerful television facade.
- **The Last Question**: A mystery where every answer reveals a secret.
- **Applause Required**: A dark comedy about an audience that is never allowed to stop clapping.
- **Live or Lose**: An action-oriented survival game with escalating challenges.
- **No One Goes Home**: A tense horror game set inside a locked studio.

A strong tone for a choose-your-own-adventure version would mix upbeat game-show language with increasingly sinister consequences.

## Core Gameplay Loop

1. Receive an objective from the host.
2. Explore one or more studio locations.
3. Collect clues, props, tools, or audience favor.
4. Return to a challenge area.
5. Make a choice or answer a question.
6. Receive a consequence.
7. Unlock a new location or reveal a story clue.
8. Repeat until the player reaches one of the endings.

## Suggested Resources

- **Nerves**: Decreases when the player makes obvious mistakes or ignores danger.
- **Audience Favor**: Increases when the player performs well or follows the show.
- **Evidence**: Key clues collected from rooms and characters.
- **Backstage Key**: Unlocks restricted production areas.
- **Time**: Certain rooms or choices become less safe as the broadcast continues.

For a beginner-friendly implementation, a single key and a short inventory may be enough. More resources can be added only after the basic branching structure works.

## Suggested Locations

### Studio Lobby

The lobby appears normal at first. Contestants wait beneath bright lights while the audience chatters beyond the doors.

Suggested actions:

- Inspect the check-in desk
- Talk to another contestant
- Search the lost-and-found bin
- Read the emergency exit notice

### Main Game Stage

The host asks the player to complete challenges for increasingly valuable prizes. Behind the stage, a locked door leads to production.

Suggested actions:

- Answer a question
- Request an audience hint
- Inspect the prize counter
- Follow the host's instructions

### Green Room

Contestants, crew members, and a frightened stage manager are crowded into a waiting room that no longer feels safe.

Suggested actions:

- Talk to the contestants
- Search abandoned cue cards
- Inspect the security monitor
- Trade information for audience favor

### Control Room

Banks of screens, switches, and microphones fill this locked technical area. It is the first place the player can learn who has been controlling the broadcast.

Suggested actions:

- Unlock the control desk
- Review the camera feeds
- Disable the emergency lock
- Find evidence about the show's creator

### Broadcast Vault

An archive contains footage that should not exist, including rehearsals from contests that supposedly never happened.

Suggested actions:

- Compare old broadcasts
- Copy evidence to the station system
- Discover the player's hidden role in the show

## Example Story Prompts

### Opening

> Welcome to Prime Time, where every question has a prize and every prize has a catch. Please take your place behind the red line.

> The first question appears on the screen:
>
> "What is behind the locked door?"
>
> The choices look impossible:
>
> 1. Admit you do not know.
> 2. Guess that the host is lying.
> 3. Refuse to play.

### A Wrong Answer

> The buzzer rings longer than it should. The lights dim. Somewhere backstage, a metal door slams.
>
> The host smiles and says, "Prime Time is not forgiving, but it is fair. Don't worry. We have plenty of time."

### Finding the Backstage Key

> Behind a stack of defunct cue cards, you find a metal key marked with the show's crown-shaped logo.
>
> It could open a restricted area. It could also be a prop designed to send you somewhere worse.

### Meeting the Stage Manager

> "You need to stop answering their questions," the stage manager whispers.
>
> "The audience does not want contestants. It wants witnesses."

## Sample Choice Events

### The Escape Door

The player finds an exit, but the host announces a bonus round onstage.

Choices:

1. Leave immediately.
2. Return to the stage for one final question.
3. Signal the other contestants to leave together.
4. Unlock the exit and wait for the others.

Consequences:

- Leaving quickly may produce an ending where the truth remains hidden.
- Completing the final question may reveal evidence.
- Teamwork may unlock the collaborative ending.
- Waiting for others may cost the player a resource or access to an escape route.

### The Fake Prize

A desk contains a suitcase, a golden trophy, and a sealed staff envelope.

Choices:

1. Open the suitcase.
2. Take the trophy as a weapon.
3. Examine the envelope.
4. Leave everything alone.

### The Camera Feed

A monitor shows the player in the green room, even though the player is currently somewhere else.

Choices:

1. Investigate the control room.
2. Ask the host about it.
3. Search the green room for hidden cameras.
4. Ignore the monitor and continue the challenge.

## Branching Structure

A small but complete project could use this structure:

```text
Title Screen
    |
Opening Broadcast
    |-- Wrong answer -> Nerves decreases -> Continue
    |-- Refuse to play -> Unlock green room access
    |
Lobby or Green Room
    |-- Lobby -> Find clue -> Control room evidence
    |-- Green Room -> Meet contestant -> Gain ally
    |
Control Room
    |-- Disable locks -> Escalate the host's behavior
    |-- Copy evidence -> Unlock reveal ending
    |
Final Challenge
    |-- Escape alone
    |-- Escape with allies
    |-- Reveal the truth
    |-- Join the host
```

## Character Suggestions

### The Host

The host is charming, fast-talking, and unfazed by danger. The player should initially believe the host is a victim. Later, evidence should suggest that the host may be the show itself, a producer, or the only person who understands the rules.

Potential personality clues:

- Never turns away from the cameras
- Uses contestant names without checking their nametags
- Repeatedly says, "The numbers don't lie"
- Knows what the player chose before it happens

### The Stage Manager

A practical character who may be trying to protect the contestants or sabotage the broadcast.

Potential motivations:

- Wants to expose the show's creators
- Is being paid to keep the contestants quiet
- Is secretly a former contestant
- Has family members trapped in earlier broadcasts

### The Contestant Ally

A contestant who appears confident but knows more than they admit.

Possible arcs:

- Helps the player find a key, then reveals a hidden motive
- Trusts the player and must be rescued
- Betrays the player for a prize
- Dies, escapes, or stays behind based on player choices

## Ending Suggestions

### Escape Ending

The player unlocks the exit and escapes the studio. The last shot is a taxi radio repeating the show's opening jingle.

### Exposure Ending

The player broadcasts the hidden footage before escaping. The studio goes dark, but the consequences are uncertain.

### Takeover Ending

The player learns how to control the broadcast and becomes the next host. This ending gives the player agency but shows the cost of that power.

### Betrayal Ending

The player leaves the others behind to guarantee freedom. The host congratulates them, then reveals the final question: "Did you win, or did you become part of the show?"

### Tragic Ending

The player fails to reach an exit before the final broadcast. Their answers become part of the show's archive.

## Scope Recommendations

To keep the project manageable:

- Use three to five locations.
- Give the player a maximum of one or two inventory items.
- Include at least three meaningful choices.
- Provide at least three endings.
- Keep the final challenge limited to one or two decisions.
- Use console or text menus instead of complex graphics.
- Let room navigation use `north`, `south`, `east`, `west`, and basic commands.
- Test every route from the start menu to an ending.

## Proposed Minimum Requirements

- A clear title and game premise
- An introduction that establishes the game-show setting
- At least four connected locations
- A room sign or description for each location
- One collectible key or item
- One lock or restricted area
- One major supporting character
- One inventory command
- One use/key action
- One good ending and one bad ending
- Clear invalid-choice handling
- A help or command menu

## Questions to Ask Before Coding

- Is the player winning the show, escaping the show, or exposing it?
- Is danger caused by supernatural forces, human villains, or both?
- Which choices change the story, and which choices only add flavor?
- What does the player carry from one location to another?
- What is the point of no return?
- How can the player learn the objective without a tutorial that breaks immersion?
- How do choices affect the final scene?
- How will the player know why they received a particular ending?

## Next Development Step

Write a small route map that identifies every room, item, required action, consequence, and ending. Once the route is clear, translate it into a menu-based C++ prototype before expanding the dialogue or adding extra systems.
