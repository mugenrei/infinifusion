# A scene

`/Script/Project.EventBase`, a kind of `Actor`.

What every scene of the story answers. Its Blueprint is `BP_EventBase_C`; [`smtvv.event_script`](../event_script.md) belongs to them.

| Function | What it does |
| --- | --- |
| [`CheckPauseEvent`](#checkpauseevent) | Tells whether the player may stop the scene now. |
| [`EndPauseMovieEvent`](#endpausemovieevent) | Lets it go on. |
| [`IsPauseMovieEvent`](#ispausemovieevent) | Tells whether the film is stopped. |
| [`IsPlayingMovieEvent`](#isplayingmovieevent) | Tells whether a film plays. |
| [`IsTalkPart`](#istalkpart) | Tells whether somebody speaks now. |
| [`PauseMovie`](#pausemovie) | Stops the film. |
| [`StartPauseMovieEvent`](#startpausemovieevent) | Stops the film and shows the window for it. |

### CheckPauseEvent

Tells whether the player may stop the scene now.

```lua
CheckPauseEvent() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### EndPauseMovieEvent

Lets it go on.

```lua
EndPauseMovieEvent()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsPauseMovieEvent

Tells whether the film is stopped.

```lua
IsPauseMovieEvent() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsPlayingMovieEvent

Tells whether a film plays.

```lua
IsPlayingMovieEvent() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsTalkPart

Tells whether somebody speaks now.

```lua
IsTalkPart() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### PauseMovie

Stops the film.

```lua
PauseMovie()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### StartPauseMovieEvent

Stops the film and shows the window for it.

```lua
StartPauseMovieEvent()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*
