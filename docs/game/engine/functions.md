# Unreal's functions, by name

The 1,049 functions that are explained. The browser's search finds part of a name.

| Function | Class | What it does |
| --- | --- | --- |
| [`Abs`](math.md#rounding-and-limits) | `KismetMathLibrary` | Without its minus sign: Lua's `math.abs`. |
| [`Abs_Int`](math.md#rounding-and-limits) | `KismetMathLibrary` | Without its minus sign: Lua's `math.abs`. |
| [`Acos`](math.md#angles) | `KismetMathLibrary` | With radians, as Lua's `math.sin` and the others. |
| [`Activate`](actors.md#actorcomponent) | `ActorComponent` | Switches it on or off, or tells which. For a particle effect that starts and ends it; many other parts do not care. `bReset` true starts anew what is already on. |
| [`Activate`](system.md#blueprintasyncactionbase) | `BlueprintAsyncActionBase` | Starts it. |
| [`ActorHasTag`](actors.md#its-parts) | `Actor` | Whether the makers gave it this word. |
| [`Add_ByteByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0. |
| [`Add_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0. |
| [`Add_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0. |
| [`Add_LinearColorLinearColor`](math.md#colours) | `KismetMathLibrary` | Each part by itself. |
| [`Add_Vector2DVector2D`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | The same with two numbers. |
| [`Add_VectorFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`. |
| [`Add_VectorVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`. |
| [`AddBinding`](scenes.md#levelsequenceactor) | `LevelSequenceActor` | Puts an actor of the map into a role of the sequence. `Binding` is the role; with `bAllowBindingsFromAsset` false only this actor has it. |
| [`AddChild`](menus.md#panelwidget) | `PanelWidget` | Puts a widget into it and gives how it lies there, its slot. |
| [`AddChildToCanvas`](menus.md#canvaspanel) | `CanvasPanel` | Puts a widget into it and gives its slot. |
| [`AddChildToOverlay`](menus.md#overlay) | `Overlay` | Puts a widget into it and gives its slot. |
| [`AddChildToVerticalBox`](menus.md#verticalbox) | `VerticalBox` | Puts a widget at its end and gives its slot. |
| [`AddComponent`](actors.md#its-parts) | `Actor` | The same by a pattern the Blueprint holds. It works only for the class the pattern is made for. |
| [`AddComponentByClass`](actors.md#its-parts) | `Actor` | Gives it a new part. With `bDeferredFinish` true its values can be set before the second call starts it. |
| [`AddControllerPitchInput`](actors.md#pawn) | `Pawn` | Turns the view, as the right stick does. |
| [`AddControllerYawInput`](actors.md#pawn) | `Pawn` | Turns the view, as the right stick does. |
| [`AddImpulse`](collision.md#falling-and-being-pushed) | `PrimitiveComponent` | One push. `bVelChange` true gives the same speed to heavy and light things. |
| [`AddInputVector`](actors.md#pawnmovementcomponent) | `PawnMovementComponent` | Pushes it in a direction for this frame. |
| [`AddMaterialReplacement`](menus.md#ssplayerwidget) | `SsPlayerWidget` | Paints one of its parts with another material. |
| [`AddMaterialReplacementPerBlendMode`](menus.md#ssplayerwidget) | `SsPlayerWidget` | The same for all parts that are mixed with the picture in one way. |
| [`AddMovementInput`](actors.md#pawn) | `Pawn` | Pushes it in a direction for this frame, as the stick does. `ScaleValue` 1 is all the way. |
| [`AddOrUpdateBlendable`](camera.md#cameracomponent) | `CameraComponent` | Lays a material over its picture, or takes it away. |
| [`AddOrUpdateBlendable`](look.md#postprocesscomponent) | `PostProcessComponent` | Lays a material over the picture; `InWeight` is how strongly, 0 takes it away. |
| [`AddOrUpdateBlendable`](look.md#postprocessvolume) | `PostProcessVolume` | Lays a material over the picture while the camera is there. |
| [`AddPitchInput`](input.md#playercontroller) | `PlayerController` | Turns the view, as the right stick does. |
| [`AddPoints`](splines.md#changing-it) | `SplineComponent` | Several at once. |
| [`AddSplinePoint`](splines.md#changing-it) | `SplineComponent` | One more point at the end, or before another. |
| [`AddSplinePointAtIndex`](splines.md#changing-it) | `SplineComponent` | One more point at the end, or before another. |
| [`AddTickPrerequisiteActor`](actors.md#its-own-time) | `Actor` | Does its work after another one did, so it sees where that one is now. |
| [`AddTickPrerequisiteActor`](actors.md#actorcomponent) | `ActorComponent` | Does its work after another one did. |
| [`AddTickPrerequisiteComponent`](actors.md#actorcomponent) | `ActorComponent` | Does its work after another one did. |
| [`AddToPlayerScreen`](menus.md#on-the-screen) | `UserWidget` | Shows it over the whole screen. The higher `ZOrder`, the further in front. The game takes the first. |
| [`AddToViewport`](menus.md#on-the-screen) | `UserWidget` | Shows it over the whole screen. The higher `ZOrder`, the further in front. The game takes the first. |
| [`AddYawInput`](input.md#playercontroller) | `PlayerController` | Turns the view, as the right stick does. |
| [`And_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | The bits of whole numbers: `a & b`, `a \| b`, `a ~ b`, `~a`. |
| [`ApplyDamage`](collision.md#destructiblecomponent) | `DestructibleComponent` | Hits it at a place; enough breaks it there. |
| [`ApplyNonResolutionSettings`](world.md#gameusersettings) | `GameUserSettings` | Makes the changed settings count, all but the resolution. |
| [`ApplyRadiusDamage`](collision.md#destructiblecomponent) | `DestructibleComponent` | The same all around a place. |
| [`Array_Add`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `table.insert(list, value)`. |
| [`Array_AddUnique`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | The same, if it is not in it yet. |
| [`Array_Append`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `table.move(other, 1, #other, #list + 1, list)`. |
| [`Array_Clear`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `list = {}`. |
| [`Array_Contains`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `for i, v in ipairs(list) do if v == value then … end end`. |
| [`Array_Find`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `for i, v in ipairs(list) do if v == value then … end end`. |
| [`Array_Get`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `list[i]`. |
| [`Array_Identical`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | Compare them one by one. |
| [`Array_Insert`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `table.insert(list, i, value)`. |
| [`Array_IsValidIndex`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `list[i] ~= nil`. |
| [`Array_LastIndex`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `#list`; in Unreal one less. |
| [`Array_Length`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `#list`. |
| [`Array_Random`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `list[math.random(#list)]`. |
| [`Array_Remove`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `table.remove(list, i)`. |
| [`Array_RemoveItem`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | Go through it and remove what is the same. |
| [`Array_Resize`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | A Lua table has no fixed size. |
| [`Array_Set`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `list[i] = value`. |
| [`Array_Shuffle`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `for i = #list, 2, -1 do local j = math.random(i) list[i], list[j] = list[j], list[i] end`. |
| [`Array_Swap`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | `list[a], list[b] = list[b], list[a]`. |
| [`AsyncLoadPrimaryAsset`](system.md#asyncactionloadprimaryasset) | `AsyncActionLoadPrimaryAsset` | Loads an asset with what belongs to it, without standing still. `Activate` starts it. |
| [`AsyncLoadPrimaryAssetList`](system.md#asyncactionloadprimaryassetlist) | `AsyncActionLoadPrimaryAssetList` | The same for a list. |
| [`Atan2`](math.md#angles) | `KismetMathLibrary` | With radians, as Lua's `math.sin` and the others. |
| [`BeginDeferredActorSpawnFromClass`](world.md#making-things) | `GameplayStatics` | Makes a new thing on the map, in two steps. After the first its values can be set, the second starts it. Give both the same transform. `CollisionHandlingOverride` is `"AlwaysSpawn"`, or the thing may not come when something stands there. The class has to be loaded: [`LoadClassAsset_Blocking`](system.md) loads it. |
| [`BeginTransaction`](system.md#nothing-happens) | `KismetSystemLibrary` | The editor's undo. The finished game does nothing. |
| [`BindToAnimationFinished`](menus.md#its-own-movements) | `UserWidget` | Tells a function of the game when it ends. A script cannot be that function; look with `IsAnimationPlaying`. |
| [`Blueprint_GetSizeX`](look.md#texture2d) | `Texture2D` | Its size in points. |
| [`Blueprint_GetSizeY`](look.md#texture2d) | `Texture2D` | Its size in points. |
| [`BooleanAND`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`. |
| [`BooleanNAND`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`. |
| [`BooleanNOR`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`. |
| [`BooleanOR`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`. |
| [`BooleanXOR`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`. |
| [`BoxTraceMulti`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with a box. `HalfSize` is half its size, `Orientation` its turn. |
| [`BoxTraceMultiForObjects`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with a box. `HalfSize` is half its size, `Orientation` its turn. |
| [`BoxTraceSingle`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with a box. `HalfSize` is half its size, `Orientation` its turn. |
| [`BoxTraceSingleByProfile`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with a box. `HalfSize` is half its size, `Orientation` its turn. |
| [`BoxTraceSingleForObjects`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with a box. `HalfSize` is half its size, `Orientation` its turn. |
| [`BreakColor`](math.md#colours) | `KismetMathLibrary` | A colour from red, green, blue and alpha, and back. |
| [`BreakDateTime`](math.md#date-and-time) | `KismetMathLibrary` | Year, month, day, hour, minute, second and millisecond of it. |
| [`BreakHitResult`](world.md#what-a-trace-met) | `GameplayStatics` | The parts of a HitResult. A script reads them by name: `hit.Actor`, `hit.Location`. See [what is where](collision.md). |
| [`BreakRotator`](math.md#turns) | `KismetMathLibrary` | A turn from its three angles, and the angles of a turn. Mind the order: Roll, Pitch, Yaw. |
| [`BreakTransform`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | One from the three, and the three from one. The second gives a Rotator. |
| [`BreakVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `v.X, v.Y, v.Z`. |
| [`BreakVector2D`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `v.X, v.Y, v.Z`. |
| [`CapsuleTraceMultiForObjects`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with the upright shape of a figure. `HalfHeight` counts from its middle to its top. |
| [`CapsuleTraceSingle`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with the upright shape of a figure. `HalfHeight` counts from its middle to its top. |
| [`CapsuleTraceSingleForObjects`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with the upright shape of a figure. `HalfHeight` counts from its middle to its top. |
| [`CaptureScene`](scenes.md#scenecapturecomponent2d) | `SceneCaptureComponent2D` | Paints it now. |
| [`Clamp`](math.md#rounding-and-limits) | `KismetMathLibrary` | Keeps a number between `Min` and `Max`. |
| [`ClampAngle`](math.md#turns) | `KismetMathLibrary` | Keeps an angle between two others, by the nearer one. |
| [`ClearAllBits`](system.md#kismetnodehelperlibrary) | `KismetNodeHelperLibrary` | What a Blueprint uses to choose each way once before one comes again. |
| [`ClearChildren`](menus.md#panelwidget) | `PanelWidget` | Takes out one, or all. |
| [`ClearSplinePoints`](splines.md#changing-it) | `SplineComponent` | Takes away one, or all. |
| [`ClientStartCameraShake`](camera.md#playercontroller) | `PlayerController` | The same as `StartCameraShake`. |
| [`ComposeRotators`](math.md#turns) | `KismetMathLibrary` | Both turns one after the other, first `A`, then `B`. Adding the angles is not the same. |
| [`ComposeTransforms`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | Both one after the other: what `A` is inside `B`. For a thing held by a hand, `A` is how it lies in the hand and `B` where the hand is. |
| [`Concat_StrStr`](text.md#parts-of-a-text) | `KismetStringLibrary` | `a .. b`. |
| [`Contains`](text.md#looking-into-a-text) | `KismetStringLibrary` | Whether one text is in the other. |
| [`Conv_BoolToByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit. |
| [`Conv_BoolToFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit. |
| [`Conv_BoolToInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit. |
| [`Conv_BoolToString`](text.md#values-as-text) | `KismetStringLibrary` | A value as text. |
| [`Conv_ByteToFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit. |
| [`Conv_ByteToInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit. |
| [`Conv_ByteToString`](text.md#values-as-text) | `KismetStringLibrary` | A value as text. |
| [`Conv_ByteToText`](text.md#kismettextlibrary) | `KismetTextLibrary` | A number from 0 to 255 as text. |
| [`Conv_ColorToLinearColor`](math.md#colours) | `KismetMathLibrary` | Between a LinearColor and the kind with whole numbers from 0 to 255 (`Color`). `InUseSRGB` true is what a screen shows. |
| [`Conv_FloatToString`](text.md#values-as-text) | `KismetStringLibrary` | A value as text. |
| [`Conv_FloatToText`](text.md#kismettextlibrary) | `KismetTextLibrary` | The same for a number with a point. The last two inputs are how many digits stand behind it, at least and at most. |
| [`Conv_FloatToVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | A table: `{ X = 1, Y = 2, Z = 3 }`. |
| [`Conv_Int64ToText`](text.md#kismettextlibrary) | `KismetTextLibrary` | A whole number as the player's language writes it. `bAlwaysSign` adds a +, `bUseGrouping` the marks between thousands, `MinimumIntegralDigits` fills up with zeros in front. |
| [`Conv_InterfaceToObject`](system.md#objects) | `KismetSystemLibrary` | The object behind an interface. A script has only the object. |
| [`Conv_IntToBool`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit. |
| [`Conv_IntToByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit. |
| [`Conv_IntToFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit. |
| [`Conv_IntToString`](text.md#values-as-text) | `KismetStringLibrary` | A value as text. |
| [`Conv_IntToText`](text.md#kismettextlibrary) | `KismetTextLibrary` | A whole number as the player's language writes it. `bAlwaysSign` adds a +, `bUseGrouping` the marks between thousands, `MinimumIntegralDigits` fills up with zeros in front. |
| [`Conv_LinearColorToColor`](math.md#colours) | `KismetMathLibrary` | Between a LinearColor and the kind with whole numbers from 0 to 255 (`Color`). `InUseSRGB` true is what a screen shows. |
| [`Conv_LinearColorToVector`](math.md#colours) | `KismetMathLibrary` | A vector's three numbers as red, green and blue, and back. |
| [`Conv_NameToString`](text.md#values-as-text) | `KismetStringLibrary` | A value as text. |
| [`Conv_NameToText`](text.md#kismettextlibrary) | `KismetTextLibrary` | From one kind of text into another. A script has only one. |
| [`Conv_ObjectToString`](text.md#values-as-text) | `KismetStringLibrary` | An object's name, without its path. |
| [`Conv_QualifiedFrameTimeToSeconds`](scenes.md#timemanagementblueprintlibrary) | `TimeManagementBlueprintLibrary` | What `GetDuration` gives, in seconds. |
| [`Conv_RotatorToString`](text.md#values-as-text) | `KismetStringLibrary` | The same for more than one number: `X=1.000 Y=2.000 Z=3.000`. |
| [`Conv_RotatorToVector`](math.md#places-and-directions) | `KismetMathLibrary` | The direction a turn points to: its front. |
| [`Conv_SoftClassReferenceToClass`](system.md#loading) | `KismetSystemLibrary` | What it names, if that is loaded. |
| [`Conv_SoftClassReferenceToString`](system.md#loading) | `KismetSystemLibrary` | The path in a reference. In a script a reference is its path already. |
| [`Conv_SoftObjectReferenceToObject`](system.md#loading) | `KismetSystemLibrary` | What it names, if that is loaded. |
| [`Conv_SoftObjectReferenceToString`](system.md#loading) | `KismetSystemLibrary` | The path in a reference. In a script a reference is its path already. |
| [`Conv_StringToFloat`](text.md#values-as-text) | `KismetStringLibrary` | The other way. What is no number gives 0. |
| [`Conv_StringToInt`](text.md#values-as-text) | `KismetStringLibrary` | The other way. What is no number gives 0. |
| [`Conv_StringToName`](text.md#values-as-text) | `KismetStringLibrary` | The other way. What is no number gives 0. |
| [`Conv_StringToText`](text.md#kismettextlibrary) | `KismetTextLibrary` | From one kind of text into another. A script has only one. |
| [`Conv_TextToString`](text.md#kismettextlibrary) | `KismetTextLibrary` | From one kind of text into another. A script has only one. |
| [`Conv_TransformToString`](text.md#values-as-text) | `KismetStringLibrary` | The same for more than one number: `X=1.000 Y=2.000 Z=3.000`. |
| [`Conv_Vector2dToString`](text.md#values-as-text) | `KismetStringLibrary` | The same for more than one number: `X=1.000 Y=2.000 Z=3.000`. |
| [`Conv_VectorToLinearColor`](math.md#colours) | `KismetMathLibrary` | A vector's three numbers as red, green and blue, and back. |
| [`Conv_VectorToRotator`](math.md#places-and-directions) | `KismetMathLibrary` | The turn that points along a direction. Its Roll is 0. |
| [`Conv_VectorToString`](text.md#values-as-text) | `KismetStringLibrary` | The same for more than one number: `X=1.000 Y=2.000 Z=3.000`. |
| [`Conv_VectorToTransform`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | A transform at this place, not turned, in its normal size. |
| [`ConvertTransformToRelative`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | Unreal's inputs are the wrong way round here: it gives `ParentTransform`, seen from `Transform`. Take `MakeRelativeTransform`. |
| [`Cos`](math.md#angles) | `KismetMathLibrary` | With radians, as Lua's `math.sin` and the others. |
| [`Create`](menus.md#widgetblueprintlibrary) | `WidgetBlueprintLibrary` | Makes a widget of one of the game's classes. It is not on the screen yet: `AddToPlayerScreen` shows it. |
| [`CreateDynamicMaterialInstance`](look.md#decalcomponent) | `DecalComponent` | Makes its material changeable and gives it. |
| [`CreateDynamicMaterialInstance`](look.md#kismetmateriallibrary) | `KismetMaterialLibrary` | A changeable copy of a material that is on nothing yet; `SetMaterial` puts it somewhere. `CreationFlags` is `"None"`. |
| [`CreateDynamicMaterialInstance`](look.md#primitivecomponent) | `PrimitiveComponent` | Puts a changeable copy of the material on that part and gives it. A second call gives the one that is there. |
| [`Cross_VectorVector`](math.md#places-and-directions) | `KismetMathLibrary` | The cross product: the direction at a right angle to both. In 2D its sign tells whether `B` lies on one side of `A` or on the other. |
| [`CrossProduct2D`](math.md#places-and-directions) | `KismetMathLibrary` | The cross product: the direction at a right angle to both. In 2D its sign tells whether `B` lies on one side of `A` or on the other. |
| [`Deactivate`](actors.md#actorcomponent) | `ActorComponent` | Switches it on or off, or tells which. For a particle effect that starts and ends it; many other parts do not care. `bReset` true starts anew what is already on. |
| [`DegAcos`](math.md#angles) | `KismetMathLibrary` | The same with degrees. |
| [`DegAsin`](math.md#angles) | `KismetMathLibrary` | The same with degrees. |
| [`DegAtan`](math.md#angles) | `KismetMathLibrary` | The same with degrees. |
| [`DegAtan2`](math.md#angles) | `KismetMathLibrary` | The same with degrees. |
| [`DegCos`](math.md#angles) | `KismetMathLibrary` | The same with degrees. |
| [`DegSin`](math.md#angles) | `KismetMathLibrary` | The same with degrees. |
| [`DegTan`](math.md#angles) | `KismetMathLibrary` | The same with degrees. |
| [`Delay`](system.md#waiting) | `KismetSystemLibrary` | Waits, in a Blueprint. The second begins again when it is asked once more. |
| [`DeprojectScreenPositionToWorld`](camera.md#playercontroller) | `PlayerController` | The other way: where the line from a point of the screen into the map begins, and its direction. |
| [`DisableInput`](actors.md#buttons) | `Actor` | Whether its Blueprint hears the buttons of a player. |
| [`Divide_ByteByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a // b`. Unreal rounds towards 0, Lua down: they differ below 0. |
| [`Divide_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0. |
| [`Divide_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a // b`. Unreal rounds towards 0, Lua down: they differ below 0. |
| [`Divide_Vector2DFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | The same with two numbers. |
| [`Divide_VectorFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`. |
| [`Divide_VectorInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`. |
| [`Divide_VectorVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`. |
| [`DoesSocketExist`](actors.md#where-it-is-1) | `SceneComponent` | Whether it has a bone or socket of this name. |
| [`Dot_VectorVector`](math.md#places-and-directions) | `KismetMathLibrary` | The dot product. For two directions of length 1: 1 when they are the same, 0 at a right angle, -1 when they are opposite. `DegAcos` makes the angle of it. |
| [`DotProduct2D`](math.md#places-and-directions) | `KismetMathLibrary` | The dot product. For two directions of length 1: 1 when they are the same, 0 at a right angle, -1 when they are opposite. `DegAcos` makes the angle of it. |
| [`DrawDebugBox`](system.md#nothing-happens) | `KismetSystemLibrary` | Draw lines and texts into the map while the game is being made. The finished game does nothing. |
| [`DrawDebugCapsule`](system.md#nothing-happens) | `KismetSystemLibrary` | Draw lines and texts into the map while the game is being made. The finished game does nothing. |
| [`DrawDebugCylinder`](system.md#nothing-happens) | `KismetSystemLibrary` | Draw lines and texts into the map while the game is being made. The finished game does nothing. |
| [`DrawDebugLine`](system.md#nothing-happens) | `KismetSystemLibrary` | Draw lines and texts into the map while the game is being made. The finished game does nothing. |
| [`DrawDebugSphere`](system.md#nothing-happens) | `KismetSystemLibrary` | Draw lines and texts into the map while the game is being made. The finished game does nothing. |
| [`DrawDebugString`](system.md#nothing-happens) | `KismetSystemLibrary` | Draw lines and texts into the map while the game is being made. The finished game does nothing. |
| [`DrawLine`](menus.md#widgetblueprintlibrary) | `WidgetBlueprintLibrary` | Draws a line. Only inside a widget's own `OnPaint`. |
| [`Ease`](math.md#movement-that-eases) | `KismetMathLibrary` | Like `Lerp`, but not evenly: `EasingFunc` gives the curve, such as `"SinusoidalInOut"`, `"EaseOut"` or `"ExpoIn"`. *In* starts slowly, *Out* ends slowly. `BlendExp` is how strong `"EaseIn"`, `"EaseOut"` and `"EaseInOut"` are (2 is usual); `Steps` counts only for `"Step"`. |
| [`EnableInput`](actors.md#buttons) | `Actor` | Whether its Blueprint hears the buttons of a player. |
| [`EndsWith`](text.md#looking-into-a-text) | `KismetStringLibrary` | Whether it begins or ends with another. |
| [`EndTransaction`](system.md#nothing-happens) | `KismetSystemLibrary` | The editor's undo. The finished game does nothing. |
| [`EqualEqual_BoolBool`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua. |
| [`EqualEqual_ByteByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua. |
| [`EqualEqual_ClassClass`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua. |
| [`EqualEqual_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua. |
| [`EqualEqual_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua. |
| [`EqualEqual_KeyKey`](input.md#kismetinputlibrary) | `KismetInputLibrary` | Whether two are the same: `a == b`. |
| [`EqualEqual_NameName`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua. |
| [`EqualEqual_ObjectObject`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua. |
| [`EqualEqual_RotatorRotator`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Whether two are the same but for a small difference, `ErrorTolerance`. |
| [`EqualEqual_SoftClassReference`](system.md#loading) | `KismetSystemLibrary` | Whether two name the same class: `a == b`. |
| [`EqualEqual_StriStri`](text.md#looking-into-a-text) | `KismetStringLibrary` | The same, with capital and small letters alike. |
| [`EqualEqual_StrStr`](text.md#looking-into-a-text) | `KismetStringLibrary` | `a == b` and `a ~= b`. |
| [`EqualEqual_TextText`](text.md#kismettextlibrary) | `KismetTextLibrary` | Whether two texts read the same, or not. |
| [`EqualEqual_TransformTransform`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Whether two are the same to the last digit. |
| [`EqualEqual_Vector2DVector2D`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Whether two are the same but for a small difference, `ErrorTolerance`. |
| [`EqualEqual_VectorVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Whether two are the same but for a small difference, `ErrorTolerance`. |
| [`EqualExactly_VectorVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Whether two are the same to the last digit. |
| [`ExecuteConsoleCommand`](system.md#console-commands) | `KismetSystemLibrary` | Runs a command, such as `"Shot showui"`, which saves a picture of the screen into the game's `Saved/Screenshots`. The finished game does not have all of Unreal's commands. For a setting such as `r.ScreenPercentage` take [`unreal.console_variable`](../../REFERENCE.md#unrealconsole_variable), which puts it back. |
| [`FadeOut`](sound.md#atomcomponent) | `AtomComponent` | Lets it get quieter for so many seconds and ends it. |
| [`FCeil`](math.md#rounding-and-limits) | `KismetMathLibrary` | The next whole number down, or up: Lua's `math.floor` and `math.ceil`. |
| [`FClamp`](math.md#rounding-and-limits) | `KismetMathLibrary` | Keeps a number between `Min` and `Max`. |
| [`FFloor`](math.md#rounding-and-limits) | `KismetMathLibrary` | The next whole number down, or up: Lua's `math.floor` and `math.ceil`. |
| [`FindDirectionClosestToWorldLocation`](splines.md#near-a-place) | `SplineComponent` | Which way the line goes there. |
| [`FindInputKeyClosestToWorldLocation`](splines.md#near-a-place) | `SplineComponent` | Which point that is, as a number between points: 1.5 is half way from point 1 to 2. |
| [`FindLocationClosestToWorldLocation`](splines.md#near-a-place) | `SplineComponent` | The place on the line that is nearest to another. |
| [`FindLookAtRotation`](math.md#places-and-directions) | `KismetMathLibrary` | The turn with which something at `Start` looks at `target`. |
| [`FindSubstring`](text.md#looking-into-a-text) | `KismetStringLibrary` | Where it starts, counted from 0; -1 when it is not there. `StartPosition` -1 looks at all of it. |
| [`FinishAddComponent`](actors.md#its-parts) | `Actor` | Gives it a new part. With `bDeferredFinish` true its values can be set before the second call starts it. |
| [`FinishSpawningActor`](world.md#making-things) | `GameplayStatics` | Makes a new thing on the map, in two steps. After the first its values can be set, the second starts it. Give both the same transform. `CollisionHandlingOverride` is `"AlwaysSpawn"`, or the thing may not come when something stands there. The class has to be loaded: [`LoadClassAsset_Blocking`](system.md) loads it. |
| [`FInterpEaseInOut`](math.md#movement-that-eases) | `KismetMathLibrary` | `Ease` with `"EaseInOut"`. |
| [`FInterpTo`](math.md#movement-that-eases) | `KismetMathLibrary` | Goes from `Current` towards `target`: fast while far away, slower as it comes near. `InterpSpeed` 5 is nearly there after a second, 10 after half of one. 0 jumps to the target. |
| [`FInterpTo_Constant`](math.md#movement-that-eases) | `KismetMathLibrary` | The same at an even pace: `InterpSpeed` is how much it moves in a second, in units or degrees. |
| [`FlushLevelStreaming`](world.md#maps) | `GameplayStatics` | Waits until all parts are there. The game stands still for so long. |
| [`FMax`](math.md#rounding-and-limits) | `KismetMathLibrary` | The larger or the smaller one: Lua's `math.max` and `math.min`. |
| [`FMin`](math.md#rounding-and-limits) | `KismetMathLibrary` | The larger or the smaller one: Lua's `math.max` and `math.min`. |
| [`FMod`](math.md#rounding-and-limits) | `KismetMathLibrary` | How often one number goes into the other, and what is left. |
| [`ForceLayoutPrepass`](menus.md#its-size) | `Widget` | Works that out now. |
| [`FTrunc`](math.md#rounding-and-limits) | `KismetMathLibrary` | Drops what is behind the point: -1.6 becomes -1. |
| [`GetActorBounds`](actors.md#where-it-is) | `Actor` | The middle and half the size of the box around all of it. `bOnlyCollidingComponents` counts only what can be touched. |
| [`GetActorEnableCollision`](actors.md#seen-or-not) | `Actor` | Whether it can be touched and stands in the way. |
| [`GetActorForwardVector`](actors.md#where-it-is) | `Actor` | Which way its front, right side and top point. |
| [`GetActorOfClass`](world.md#finding-things) | `GameplayStatics` | The first thing of a class, or no object. The classes that stand on it count too. |
| [`GetActorRightVector`](actors.md#where-it-is) | `Actor` | Which way its front, right side and top point. |
| [`GetActorScale3D`](actors.md#where-it-is) | `Actor` | Its size: 1 is normal. |
| [`GetActorTickInterval`](actors.md#its-own-time) | `Actor` | How many seconds between two times; 0 is each frame. |
| [`GetActorUpVector`](actors.md#where-it-is) | `Actor` | Which way its front, right side and top point. |
| [`GetAllActorsOfClass`](world.md#finding-things) | `GameplayStatics` | All of them. Characters of the game are Pawns, not Characters: `"/Script/Engine.Character"` finds none. |
| [`GetAllActorsOfClassWithTag`](world.md#finding-things) | `GameplayStatics` | All with a word the makers gave them. |
| [`GetAllActorsWithInterface`](world.md#finding-things) | `GameplayStatics` | All that promise a set of functions. |
| [`GetAllActorsWithTag`](world.md#finding-things) | `GameplayStatics` | All with a word the makers gave them. |
| [`GetAllChildActors`](actors.md#holding-on-to-each-other) | `Actor` | Those it has as its own parts. |
| [`GetAllChildren`](menus.md#panelwidget) | `PanelWidget` | What is in it: all, how many, or one, counted from 0. |
| [`GetAllSocketNames`](actors.md#where-it-is-1) | `SceneComponent` | The names of all of them. |
| [`GetAllWidgetsOfClass`](menus.md#widgetblueprintlibrary) | `WidgetBlueprintLibrary` | All widgets of a class that are there, also hidden ones. `TopLevelOnly` true gives only those that lie on the screen themselves, not inside others. |
| [`GetAnchors`](menus.md#canvaspanelslot) | `CanvasPanelSlot` | From where in the panel its place counts: `{ Minimum = { X = 1, Y = 0 }, Maximum = { X = 1, Y = 0 } }` is the top right corner. Two different points stretch it between them. |
| [`GetAnimationCurrentTime`](menus.md#its-own-movements) | `UserWidget` | Where in it, in seconds. |
| [`GetAnimationMode`](meshes.md#playing-one-animation) | `SkeletalMeshComponent` | Who moves the figure: `"AnimationBlueprint"` its Blueprint, `"AnimationSingleNode"` the one animation. |
| [`GetAnimInstance`](meshes.md#its-blueprint-for-animations) | `SkeletalMeshComponent` | The object that decides what is played. |
| [`GetArriveTangentAtSplinePoint`](splines.md#its-points) | `SplineComponent` | How the line comes to a point, and how it leaves it. |
| [`GetAsset`](system.md#assetregistryhelpers) | `AssetRegistryHelpers` | Loads what an entry of the list names. |
| [`GetAssetRegistry`](system.md#assetregistryhelpers) | `AssetRegistryHelpers` | The list itself, for the functions below. |
| [`GetAssetsByClass`](system.md#assetregistry) | `AssetRegistry` | All entries of one class, such as `CharaMotionTable`, loaded or not. |
| [`GetAtomCueByIndex`](sound.md#soundatomcuesheet) | `SoundAtomCueSheet` | One of them by its number. |
| [`GetAttachedActors`](actors.md#holding-on-to-each-other) | `Actor` | What hangs on it. |
| [`GetAttachParent`](actors.md#holding-on-to-each-other-1) | `SceneComponent` | What it hangs on; all of them up to the root. |
| [`GetAttachParentActor`](actors.md#holding-on-to-each-other) | `Actor` | What it hangs on. |
| [`GetAxes`](math.md#places-and-directions) | `KismetMathLibrary` | All three at once: front, right, up. |
| [`GetBaseFilename`](text.md#blueprintpathslibrary) | `BlueprintPathsLibrary` | The name without its ending. `bRemovePath` false keeps the folder. |
| [`GetBaseMaterial`](look.md#materialinterface) | `MaterialInterface` | The material it is made from, at the end of the row of its parents. |
| [`GetBrushResourceAsTexture2D`](menus.md#widgetblueprintlibrary) | `WidgetBlueprintLibrary` | The picture in a *brush*, which is what an `Image` paints with. |
| [`GetCachedGeometry`](menus.md#its-size) | `Widget` | Where it was painted last. A script cannot read what it gives: the call ends in an error. |
| [`GetCameraLocation`](camera.md#playercameramanager) | `PlayerCameraManager` | Where it is and where it looks. |
| [`GetCameraRotation`](camera.md#playercameramanager) | `PlayerCameraManager` | Where it is and where it looks. |
| [`GetCharacterArrayFromString`](text.md#parts-of-a-text) | `KismetStringLibrary` | Its letters, as a list. |
| [`GetChildAt`](menus.md#panelwidget) | `PanelWidget` | What is in it: all, how many, or one, counted from 0. |
| [`GetChildComponent`](actors.md#holding-on-to-each-other-1) | `SceneComponent` | What hangs on it. `bIncludeAllDescendants` also gives what hangs on those. |
| [`GetChildrenComponents`](actors.md#holding-on-to-each-other-1) | `SceneComponent` | What hangs on it. `bIncludeAllDescendants` also gives what hangs on those. |
| [`GetChildrenCount`](menus.md#panelwidget) | `PanelWidget` | What is in it: all, how many, or one, counted from 0. |
| [`GetCineCameraComponent`](camera.md#cinecameraactor) | `CineCameraActor` | Its camera, with lens and focus. |
| [`GetClassDisplayName`](system.md#objects) | `KismetSystemLibrary` | The name of a class without its path. |
| [`GetCollisionObjectType`](collision.md#what-it-is-for-others) | `PrimitiveComponent` | Its kind. |
| [`GetCollisionProfileName`](collision.md#what-it-is-for-others) | `PrimitiveComponent` | Its profile. A part whose answers were changed one by one has `Custom`. |
| [`GetCollisionResponseToChannel`](collision.md#what-it-is-for-others) | `PrimitiveComponent` | Its answer to a kind or trace, or to all: `"ECR_Ignore"`, `"ECR_Overlap"` or `"ECR_Block"`. |
| [`GetComponentByClass`](actors.md#its-parts) | `Actor` | Its first component of a class, such as `"/Script/Engine.SkeletalMeshComponent"`. |
| [`GetComponentsByInterface`](actors.md#its-parts) | `Actor` | All of a class, those of them with a word, or all that promise a set of functions. |
| [`GetComponentsByTag`](actors.md#its-parts) | `Actor` | All of a class, those of them with a word, or all that promise a set of functions. |
| [`GetConsoleVariableFloatValue`](system.md#console-commands) | `KismetSystemLibrary` | What such a setting is. 0 when there is none with this name. |
| [`GetConsoleVariableIntValue`](system.md#console-commands) | `KismetSystemLibrary` | What such a setting is. 0 when there is none with this name. |
| [`GetController`](actors.md#pawn) | `Pawn` | Who moves it. |
| [`GetControlRotation`](actors.md#controller) | `Controller` | Which way it looks; for the player that is the camera's turn on the map. |
| [`GetCueName`](sound.md#atomcomponent) | `AtomComponent` | The name of its sound, such as `BGM_D05`. |
| [`GetCullingBoundaryDistanceToUse`](sound.md#soundatomcue) | `SoundAtomCue` | From how far away it is no longer played. |
| [`GetCurrentActiveMontage`](meshes.md#montages) | `AnimInstance` | The one that plays. |
| [`GetCurrentCulture`](text.md#kismetinternationalizationlibrary) | `KismetInternationalizationLibrary` | The language of the texts, such as `en`, `ja` or `zh-Hans`. |
| [`GetCurrentLanguage`](text.md#kismetinternationalizationlibrary) | `KismetInternationalizationLibrary` | The language of the texts, such as `en`, `ja` or `zh-Hans`. |
| [`GetCurrentLevelName`](world.md#maps) | `GameplayStatics` | The name of the map, such as `LV_m061_Persistent`. |
| [`GetCurrentStateName`](meshes.md#animinstance) | `AnimInstance` | The name of what the figure does in one of its state machines, such as standing or running. `MachineIndex` counts from 0. |
| [`GetCurveValue`](meshes.md#animinstance) | `AnimInstance` | The number an animation gives under this name, such as how far a mouth is open. |
| [`GetDataTableRowFromName`](system.md#datatablefunctionlibrary) | `DataTableFunctionLibrary` | One row. Not for a script: it gives a value of any type. |
| [`GetDataTableRowNames`](system.md#datatablefunctionlibrary) | `DataTableFunctionLibrary` | The names of all rows. |
| [`GetDecalMaterial`](look.md#decalcomponent) | `DecalComponent` | Its material. |
| [`GetDesiredSize`](menus.md#its-size) | `Widget` | How much room it wants. After a change it is right in the next frame, or after `ForceLayoutPrepass`. |
| [`GetDirectionAtDistanceAlongSpline`](splines.md#along-the-line) | `SplineComponent` | Which way it goes there, as a direction of length 1. |
| [`GetDirectionAtSplinePoint`](splines.md#its-points) | `SplineComponent` | Which way the line goes there, and where its top points. |
| [`GetDisplayName`](system.md#objects) | `KismetSystemLibrary` | Its name without its path. |
| [`GetDistanceAlongSplineAtSplineInputKey`](splines.md#near-a-place) | `SplineComponent` | The place, or the distance from the start, for such a number. |
| [`GetDistanceAlongSplineAtSplinePoint`](splines.md#its-points) | `SplineComponent` | How far from the start a point is. |
| [`GetDistanceTo`](actors.md#where-it-is) | `Actor` | How far another actor is. |
| [`GetDrawStrLen`](menus.md#atrichtext) | `AtRichText` | How many letters are shown now, while the text is being written out. |
| [`GetDuration`](scenes.md#moviescenesequenceplayer) | `MovieSceneSequencePlayer` | How long it is, in frames and how many of them make a second. |
| [`GetDynamicMaterial`](menus.md#image) | `Image` | Its material, made changeable: `SetScalarParameterValue` then moves a bar or changes a glow. |
| [`GetEffectMaterial`](menus.md#retainerbox) | `RetainerBox` | The material that picture goes through. |
| [`GetEndPosition`](splines.md#splinemeshcomponent) | `SplineMeshComponent` | The same, to read. |
| [`GetEndTangent`](splines.md#splinemeshcomponent) | `SplineMeshComponent` | The same, to read. |
| [`GetEndTime`](menus.md#widgetanimation) | `WidgetAnimation` | How long it is, in seconds. |
| [`GetEnumeratorName`](system.md#kismetnodehelperlibrary) | `KismetNodeHelperLibrary` | The name of a number in a set of names, with the set before it: `E_BAD_STATUS::E_BAD_STATUS_DEAD`. |
| [`GetEnumeratorUserFriendlyName`](system.md#kismetnodehelperlibrary) | `KismetNodeHelperLibrary` | The name alone. |
| [`GetEnumeratorValueFromIndex`](system.md#kismetnodehelperlibrary) | `KismetNodeHelperLibrary` | The number of the first, second, … of them, counted from 0. |
| [`GetFloatValue`](scenes.md#curvefloat) | `CurveFloat` | Its value at a time. |
| [`GetForwardVector`](math.md#places-and-directions) | `KismetMathLibrary` | The direction a turn points to: its front. |
| [`GetForwardVector`](actors.md#where-it-is-1) | `SceneComponent` | Which way its front and its top point. |
| [`GetFOVAngle`](camera.md#playercameramanager) | `PlayerCameraManager` | How wide it sees, in degrees. |
| [`GetFrameCount`](system.md#waiting) | `KismetSystemLibrary` | How many frames the game has painted. |
| [`GetFrameNumber`](sound.md#manacomponent) | `ManaComponent` | How far it is, as a time and in frames. |
| [`GetGameInstance`](world.md#the-player) | `GameplayStatics` | The one object that lives from start to end, whatever map is there. The game keeps its data in it. |
| [`GetGameMode`](world.md#the-player) | `GameplayStatics` | The object with the rules of the map: `ProjectGameMode_Main_C` on the maps, others at the start and in Tokyo. |
| [`GetGameTimeInSeconds`](system.md#waiting) | `KismetSystemLibrary` | Seconds since the map began, without pauses. |
| [`GetGameTimeSinceCreation`](actors.md#its-own-time) | `Actor` | How many seconds it has been there. |
| [`GetGameUserSettings`](world.md#gameusersettings) | `GameUserSettings` | The object with the settings. |
| [`GetGlobalTimeDilation`](world.md#time) | `GameplayStatics` | How fast it goes now. |
| [`GetInputAnalogKeyState`](input.md#playercontroller) | `PlayerController` | How far a trigger is pulled, 0 to 1. |
| [`GetInputAnalogStickState`](input.md#playercontroller) | `PlayerController` | Where a stick is, `"CAS_LeftStick"` or `"CAS_RightStick"`: right and up are 1. |
| [`GetInputAxisValue`](actors.md#buttons) | `Actor` | How far a stick or trigger is pushed, by the game's name for it. Only while its input is on. |
| [`GetInputKeyTimeDown`](input.md#playercontroller) | `PlayerController` | How long it has been held, in seconds. |
| [`GetInstanceAssetPlayerTimeFraction`](meshes.md#animinstance) | `AnimInstance` | How long the animation of a state still goes on, in seconds; or how much of it is over, 0 to 1. The numbers are the Blueprint's own. |
| [`GetInstanceAssetPlayerTimeFromEnd`](meshes.md#animinstance) | `AnimInstance` | How long the animation of a state still goes on, in seconds; or how much of it is over, 0 to 1. The numbers are the Blueprint's own. |
| [`GetInstancePartPlayFrame`](menus.md#ssplayerwidget) | `SsPlayerWidget` | By name and use, the frame of an animation inside it that one of its parts shows. |
| [`GetKey`](input.md#what-a-menu-gets) | `KismetInputLibrary` | The key of the event. |
| [`GetLastInputVector`](actors.md#pawnmovementcomponent) | `PawnMovementComponent` | Where it was pushed last. |
| [`GetLastMovementInputVector`](actors.md#pawn) | `Pawn` | Where it was pushed last. |
| [`GetLeaveTangentAtSplinePoint`](splines.md#its-points) | `SplineComponent` | How the line comes to a point, and how it leaves it. |
| [`GetLevelScriptActor`](world.md#levelstreaming) | `LevelStreaming` | The thing that runs the part's own script. |
| [`GetLinearColorValue`](scenes.md#curvelinearcolor) | `CurveLinearColor` | Its value at a time. |
| [`GetLocationAtDistanceAlongSpline`](splines.md#along-the-line) | `SplineComponent` | Where it is after so many centimetres, which way it goes there, or both with its size. |
| [`GetLocationAtSplineInputKey`](splines.md#near-a-place) | `SplineComponent` | The place, or the distance from the start, for such a number. |
| [`GetLocationAtSplinePoint`](splines.md#its-points) | `SplineComponent` | Where a point is, how it is turned, how large, or all three. |
| [`GetMaterial`](look.md#primitivecomponent) | `PrimitiveComponent` | The material of one part of the mesh, counted from 0. |
| [`GetMaterials`](meshes.md#meshcomponent) | `MeshComponent` | The material of each part of the mesh, in order, `nil` for none ([`infinifusion.null`](../../REFERENCE.md#infinifusion) in the list). |
| [`GetMaterials`](system.md#skeletalmesh) | `SkeletalMesh` | Its own materials, with the names of its parts. |
| [`GetMaterialSlotNames`](meshes.md#meshcomponent) | `MeshComponent` | The names of those parts. [`unreal.material`](../../REFERENCE.md#unrealmaterial) takes them. |
| [`GetMaxElement`](math.md#places-and-directions) | `KismetMathLibrary` | The largest or smallest of the three numbers. |
| [`GetMinElement`](math.md#places-and-directions) | `KismetMathLibrary` | The largest or smallest of the three numbers. |
| [`GetMovementComponent`](actors.md#pawn) | `Pawn` | Its part for walking. |
| [`GetNotifyName`](meshes.md#animnotify) | `AnimNotify` | Its name. |
| [`GetNumActiveParticles`](look.md#particlesystemcomponent) | `ParticleSystemComponent` | How many particles it has now. |
| [`GetNumberOfSplinePoints`](splines.md#its-points) | `SplineComponent` | How many it has. |
| [`GetNumLODs`](meshes.md#skinnedmeshcomponent) | `SkinnedMeshComponent` | How many levels of detail the mesh has. |
| [`GetNumMaterials`](look.md#primitivecomponent) | `PrimitiveComponent` | How many parts it has. |
| [`GetObjectClass`](world.md#finding-things) | `GameplayStatics` | The class of an object, as its path. |
| [`GetObjectName`](system.md#objects) | `KismetSystemLibrary` | Its name without its path. |
| [`GetOffsets`](menus.md#canvaspanelslot) | `CanvasPanelSlot` | Place and size in one, as `Left`, `Top`, `Right`, `Bottom`. When it is not stretched, `Right` and `Bottom` are its width and height. |
| [`GetOverlappingActors`](actors.md#touching) | `Actor` | What it touches now. `ClassFilter` keeps only one class. |
| [`GetOverlappingActors`](collision.md#what-it-touches) | `PrimitiveComponent` | What it touches now, for kinds it notices. |
| [`GetOverlappingComponents`](actors.md#touching) | `Actor` | What it touches now. `ClassFilter` keeps only one class. |
| [`GetOverlappingComponents`](collision.md#what-it-touches) | `PrimitiveComponent` | What it touches now, for kinds it notices. |
| [`GetOwner`](actors.md#holding-on-to-each-other) | `Actor` | The actor it belongs to. That says nothing about its place. |
| [`GetOwner`](actors.md#actorcomponent) | `ActorComponent` | The actor it is a part of. |
| [`GetParentActor`](actors.md#holding-on-to-each-other) | `Actor` | The actor that has it as a part (a child actor). |
| [`GetParentBone`](meshes.md#skinnedmeshcomponent) | `SkinnedMeshComponent` | The bone this bone hangs on; `None` for the first or an unknown one. |
| [`GetParentComponents`](actors.md#holding-on-to-each-other-1) | `SceneComponent` | What it hangs on; all of them up to the root. |
| [`GetPartTransform`](menus.md#ssplayerwidget) | `SsPlayerWidget` | Whether it has a part with this name, and where that is now, turned how, and how large. |
| [`GetPhysicsAsset`](system.md#skeletalmesh) | `SkeletalMesh` | The shapes its bones have for falling and being hit. |
| [`GetPI`](math.md#angles) | `KismetMathLibrary` | Lua's `math.pi`. |
| [`GetPixelDensity`](system.md#headmounteddisplayfunctionlibrary) | `HeadMountedDisplayFunctionLibrary` | How finely the picture for glasses is painted. Only a menu of the makers asks. |
| [`GetPlaybackPosition`](scenes.md#timelinecomponent) | `TimelineComponent` | Where it is, in seconds. |
| [`GetPlayerCameraManager`](world.md#the-player) | `GameplayStatics` | Where the camera is and where it looks. |
| [`GetPlayerController`](world.md#the-player) | `GameplayStatics` | What stands between the buttons and the figure. It knows the camera and the mouse: [the camera](camera.md), [keys](input.md). |
| [`GetPlayerPawn`](world.md#the-player) | `GameplayStatics` | The figure that is played now: on the map the Nahobino, in the story also others. No object at the title and while a map loads. |
| [`GetPlayFrame`](menus.md#ssplayerwidget) | `SsPlayerWidget` | Which frame it shows. The game sets bars and gauges this way: one frame for each value. |
| [`GetPlayingAnimationIndex`](menus.md#ssplayerwidget) | `SsPlayerWidget` | What plays, as two names or two numbers. |
| [`GetPlayingAnimationName`](menus.md#ssplayerwidget) | `SsPlayerWidget` | What plays, as two names or two numbers. |
| [`GetPlayLength`](meshes.md#animsequencebase) | `AnimSequenceBase` | How long it is, in seconds. |
| [`GetPlayRate`](meshes.md#playing-one-animation) | `SkeletalMeshComponent` | How fast: 1 is normal, below 0 backwards. |
| [`GetPlayRate`](menus.md#ssplayerwidget) | `SsPlayerWidget` | How fast it plays. |
| [`GetPosition`](menus.md#canvaspanelslot) | `CanvasPanelSlot` | Its place, counted from its anchor. |
| [`GetPostProcessInstance`](meshes.md#its-blueprint-for-animations) | `SkeletalMeshComponent` | The one that works after it, for hair and cloth, if the mesh has one. |
| [`GetProjectSavedDirectory`](system.md#the-game) | `KismetSystemLibrary` | The folder of the game's settings and pictures. |
| [`GetRealTimeSeconds`](world.md#time) | `GameplayStatics` | The same with pauses. |
| [`GetRelativeTransform`](actors.md#where-it-is-1) | `SceneComponent` | All three as seen from what it hangs on. |
| [`GetRelevantAnimTimeRemaining`](meshes.md#animinstance) | `AnimInstance` | How long the animation of a state still goes on, in seconds; or how much of it is over, 0 to 1. The numbers are the Blueprint's own. |
| [`GetRenderOpacity`](menus.md#seen-or-not) | `Widget` | How solid it is, with all that is in it: 0 to 1. It keeps its room. |
| [`GetRightVector`](math.md#places-and-directions) | `KismetMathLibrary` | The right side and the top of a turn. |
| [`GetRotationAtDistanceAlongSpline`](splines.md#along-the-line) | `SplineComponent` | Where it is after so many centimetres, which way it goes there, or both with its size. |
| [`GetRotationAtSplinePoint`](splines.md#its-points) | `SplineComponent` | Where a point is, how it is turned, how large, or all three. |
| [`GetScalarParameterValue`](look.md#kismetmateriallibrary) | `KismetMaterialLibrary` | A number or colour many materials share, in a *parameter collection*, such as the wind. |
| [`GetScaleAtSplinePoint`](splines.md#its-points) | `SplineComponent` | Where a point is, how it is turned, how large, or all three. |
| [`GetScaledBoxExtent`](collision.md#boxcomponent) | `BoxComponent` | Half its size, without and with its scale. |
| [`GetScaledCapsuleHalfHeight`](collision.md#capsulecomponent) | `CapsuleComponent` | The same, with its scale. |
| [`GetScaledCapsuleHalfHeight_WithoutHemisphere`](collision.md#capsulecomponent) | `CapsuleComponent` | Half its height without the round end. |
| [`GetScaledCapsuleRadius`](collision.md#capsulecomponent) | `CapsuleComponent` | The same, with its scale. |
| [`GetScrollOffset`](menus.md#scrollbox) | `ScrollBox` | How far it is scrolled, and how far it can be. |
| [`GetScrollOffsetOfEnd`](menus.md#scrollbox) | `ScrollBox` | How far it is scrolled, and how far it can be. |
| [`GetSequence`](scenes.md#levelsequenceactor) | `LevelSequenceActor` | Which sequence it plays. |
| [`GetSequencePlayer`](scenes.md#levelsequenceactor) | `LevelSequenceActor` | Its player, for the functions below. |
| [`GetShapeScale`](collision.md#spherecomponent) | `SphereComponent` | Its scale as one number: the smallest of the three. |
| [`GetSize`](menus.md#canvaspanelslot) | `CanvasPanelSlot` | Its size. |
| [`GetSocketLocation`](actors.md#where-it-is-1) | `SceneComponent` | Where a bone or socket is now: a hand, a head, the tip of a sword. A name it does not have gives the component's own place, so ask `DoesSocketExist` first. `TransformSpace` is `"RTS_World"` for the map. |
| [`GetSocketRotation`](actors.md#where-it-is-1) | `SceneComponent` | Where a bone or socket is now: a hand, a head, the tip of a sword. A name it does not have gives the component's own place, so ask `DoesSocketExist` first. `TransformSpace` is `"RTS_World"` for the map. |
| [`GetSocketTransform`](actors.md#where-it-is-1) | `SceneComponent` | Where a bone or socket is now: a hand, a head, the tip of a sword. A name it does not have gives the component's own place, so ask `DoesSocketExist` first. `TransformSpace` is `"RTS_World"` for the map. |
| [`GetSpectatorPawn`](camera.md#playercontroller) | `PlayerController` | The figure of somebody who only looks on. |
| [`GetSplineLength`](splines.md#along-the-line) | `SplineComponent` | How long it is. |
| [`GetSplinePointType`](splines.md#its-points) | `SplineComponent` | How the line goes from there: `"Curve"`, `"Linear"` straight, `"Constant"`, `"CurveClamped"` or `"CurveCustomTangent"`. |
| [`GetStartPosition`](splines.md#splinemeshcomponent) | `SplineMeshComponent` | The same, to read. |
| [`GetStartTangent`](splines.md#splinemeshcomponent) | `SplineMeshComponent` | The same, to read. |
| [`GetStaticMaterials`](meshes.md#staticmesh) | `StaticMesh` | Its own materials, with the names of its parts. |
| [`GetStatus`](sound.md#manacomponent) | `ManaComponent` | What it is doing. |
| [`GetStreamingLevel`](world.md#maps) | `GameplayStatics` | The part with this name, for the functions of `LevelStreaming`. |
| [`GetStrLenExcludingTag`](menus.md#atrichtext) | `AtRichText` | How many letters it has without its tags. |
| [`GetSubPaths`](system.md#assetregistry) | `AssetRegistry` | The folders below a folder. |
| [`GetTangentAtDistanceAlongSpline`](splines.md#along-the-line) | `SplineComponent` | The same with its strength: how hard the line is pulled that way. |
| [`GetText`](menus.md#atrichtext) | `AtRichText` | What it says, with its tags. |
| [`GetText`](menus.md#editabletextbox) | `EditableTextBox` | What is in it. |
| [`GetText`](menus.md#textblock) | `TextBlock` | What it says. |
| [`GetTickableWhenPaused`](actors.md#its-own-time) | `Actor` | Whether it goes on while the game is paused. |
| [`GetTime`](sound.md#manacomponent) | `ManaComponent` | How far it is, as a time and in frames. |
| [`GetTimelineLength`](scenes.md#timelinecomponent) | `TimelineComponent` | How long it is, in seconds. |
| [`GetTimeRange`](scenes.md#curvebase) | `CurveBase` | Where it begins and ends. |
| [`GetTimeSeconds`](world.md#time) | `GameplayStatics` | Seconds since the map began, without pauses. |
| [`GetTotalSeconds`](math.md#date-and-time) | `KismetMathLibrary` | A length of time in seconds. |
| [`GetTransform`](actors.md#where-it-is) | `Actor` | All three. |
| [`GetTransformAtDistanceAlongSpline`](splines.md#along-the-line) | `SplineComponent` | Where it is after so many centimetres, which way it goes there, or both with its size. |
| [`GetTransformAtSplinePoint`](splines.md#its-points) | `SplineComponent` | Where a point is, how it is turned, how large, or all three. |
| [`GetTransformAtTime`](splines.md#along-the-line) | `SplineComponent` | The same by time: 0 is the start, its `Duration` the end. `bUseConstantVelocity` true goes evenly. |
| [`GetUnfixedCameraPosition`](camera.md#springarmcomponent) | `SpringArmComponent` | Where the camera would be if no wall were in the way. |
| [`GetUnmarkedBit`](system.md#kismetnodehelperlibrary) | `KismetNodeHelperLibrary` | What a Blueprint uses to choose each way once before one comes again. |
| [`GetUnscaledBoxExtent`](collision.md#boxcomponent) | `BoxComponent` | Half its size, without and with its scale. |
| [`GetUnscaledCapsuleHalfHeight`](collision.md#capsulecomponent) | `CapsuleComponent` | Half its height without its scale. |
| [`GetUpVector`](math.md#places-and-directions) | `KismetMathLibrary` | The right side and the top of a turn. |
| [`GetUpVector`](actors.md#where-it-is-1) | `SceneComponent` | Which way its front and its top point. |
| [`GetUpVectorAtDistanceAlongSpline`](splines.md#along-the-line) | `SplineComponent` | Which way its top points there. |
| [`GetUpVectorAtSplinePoint`](splines.md#its-points) | `SplineComponent` | Which way the line goes there, and where its top points. |
| [`GetValidValue`](system.md#kismetnodehelperlibrary) | `KismetNodeHelperLibrary` | The number itself if it belongs to the set, otherwise the last one of it. |
| [`GetValue`](menus.md#slider) | `Slider` | Where it is, 0 to 1 if its makers left it so. |
| [`GetVectorParameterValue`](look.md#kismetmateriallibrary) | `KismetMaterialLibrary` | A number or colour many materials share, in a *parameter collection*, such as the wind. |
| [`GetVectorValue`](scenes.md#curvevector) | `CurveVector` | Its value at a time. |
| [`GetVelocity`](actors.md#where-it-is) | `Actor` | How fast it moves, in centimetres a second, and in which direction. Only for what moves by physics or by a movement component. |
| [`GetViewportScale`](menus.md#widgetlayoutlibrary) | `WidgetLayoutLibrary` | How many points of the screen one point of a menu is: 1.33 for a picture 1440 high. |
| [`GetViewportSize`](camera.md#playercontroller) | `PlayerController` | How large the picture is, in points. |
| [`GetViewportSize`](menus.md#widgetlayoutlibrary) | `WidgetLayoutLibrary` | How large the picture really is, in points of the screen. |
| [`GetViewTarget`](actors.md#controller) | `Controller` | What the camera shows: the figure, or a camera in a scene. |
| [`GetVisibility`](menus.md#seen-or-not) | `Widget` | `"Visible"` shown; `"HitTestInvisible"` and `"SelfHitTestInvisible"` shown, but the mouse goes through; `"Hidden"` gone, its room stays empty; `"Collapsed"` gone with its room. Hide things with `"Collapsed"` and show them with `"SelfHitTestInvisible"`, as the game does. |
| [`GetWorldDeltaSeconds`](world.md#time) | `GameplayStatics` | How long the last frame was, in game time: 0 while the game is paused. A tick's own `frame.seconds` goes on. |
| [`Greater_ByteByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`Greater_DateTimeDateTime`](math.md#date-and-time) | `KismetMathLibrary` | Whether `A` is later than `B`. |
| [`Greater_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`Greater_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`GreaterEqual_ByteByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`GreaterEqual_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`GreaterEqual_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`GreaterGreater_VectorRotator`](math.md#places-and-directions) | `KismetMathLibrary` | Turns a vector: `{ X = 100 }` becomes 100 to the front of that turn. |
| [`Handled`](menus.md#widgetblueprintlibrary) | `WidgetBlueprintLibrary` | The answers a widget gives to a key: it was for me, or let the next one have it. |
| [`HasUnmarkedBit`](system.md#kismetnodehelperlibrary) | `KismetNodeHelperLibrary` | What a Blueprint uses to choose each way once before one comes again. |
| [`HideBoneByName`](meshes.md#skinnedmeshcomponent) | `SkinnedMeshComponent` | Makes a bone and all that hangs on it vanish, and brings it back. `PhysBodyOption` is `"PBO_None"`. |
| [`HSVToRGB`](math.md#colours) | `KismetMathLibrary` | A colour by hue (0 to 360), saturation and brightness. |
| [`InRange_FloatFloat`](math.md#rounding-and-limits) | `KismetMathLibrary` | Whether a number lies between two others. The last two inputs say whether the ends count. |
| [`InRange_IntInt`](math.md#rounding-and-limits) | `KismetMathLibrary` | Whether a number lies between two others. The last two inputs say whether the ends count. |
| [`InverseTransformDirection`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | A place or a direction of the world, from something's point of view: `Y` above 0 is to its right. |
| [`InverseTransformLocation`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | A place or a direction of the world, from something's point of view: `Y` above 0 is to its right. |
| [`InvertTransform`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | The transform that undoes this one. |
| [`IsActive`](actors.md#actorcomponent) | `ActorComponent` | Switches it on or off, or tells which. For a particle effect that starts and ends it; many other parts do not care. `bReset` true starts anew what is already on. |
| [`IsActorTickEnabled`](actors.md#its-own-time) | `Actor` | Whether it does its work in each frame. Off, it stands still but stays. |
| [`IsAnimationPlaying`](menus.md#its-own-movements) | `UserWidget` | Whether this one plays, or any. |
| [`IsAnyMontagePlaying`](meshes.md#montages) | `AnimInstance` | Whether it plays; whether it is there and has not begun to fade out; whether any plays. |
| [`IsClosedLoop`](splines.md#changing-it) | `SplineComponent` | Whether its end goes back to its start. |
| [`IsEmpty`](text.md#looking-into-a-text) | `KismetStringLibrary` | `text == ""`. |
| [`IsGamePaused`](world.md#time) | `GameplayStatics` | Whether it is paused. |
| [`IsGravityEnabled`](collision.md#falling-and-being-pushed) | `PrimitiveComponent` | Whether it falls. |
| [`IsHovered`](menus.md#mouse-and-keyboard) | `Widget` | Whether the mouse is on it. |
| [`IsInputKeyDown`](input.md#playercontroller) | `PlayerController` | Whether it is held. |
| [`IsInViewport`](menus.md#on-the-screen) | `UserWidget` | Whether it is on the screen itself, not inside another. |
| [`IsLevelLoaded`](world.md#levelstreaming) | `LevelStreaming` | Whether it is in memory, and whether it is shown. |
| [`IsLevelVisible`](world.md#levelstreaming) | `LevelStreaming` | Whether it is in memory, and whether it is shown. |
| [`IsLoadingAssets`](system.md#assetregistry) | `AssetRegistry` | Whether the list is still being read. |
| [`IsLookInputIgnored`](actors.md#controller) | `Controller` | Whether walking or looking around is switched off. Each `true` needs its own `false`: Unreal counts them. |
| [`IsMoveInputIgnored`](actors.md#controller) | `Controller` | Whether walking or looking around is switched off. Each `true` needs its own `false`: Unreal counts them. |
| [`IsMovingOnGround`](actors.md#navmovementcomponent) | `NavMovementComponent` | Whether it stands or walks on the ground, not falls. |
| [`IsNumeric`](text.md#looking-into-a-text) | `KismetStringLibrary` | Whether it is a number. |
| [`IsPaused`](sound.md#atomcomponent) | `AtomComponent` | Stops it with `true`, lets it go on with `false`; whether it is stopped. |
| [`IsPaused`](sound.md#manacomponent) | `ManaComponent` | Stops it with `true`, lets it go on with `false`; whether it is stopped. |
| [`IsPlayerControlled`](actors.md#pawn) | `Pawn` | Whether the player does. |
| [`IsPlaying`](sound.md#atomcomponent) | `AtomComponent` | Whether it plays. |
| [`IsPlaying`](sound.md#manacomponent) | `ManaComponent` | Whether it plays. |
| [`IsPlaying`](meshes.md#playing-one-animation) | `SkeletalMeshComponent` | Whether it plays. |
| [`IsPlaying`](scenes.md#timelinecomponent) | `TimelineComponent` | Whether it plays, and whether backwards. |
| [`IsPlaying`](scenes.md#moviescenesequenceplayer) | `MovieSceneSequencePlayer` | Whether it plays. |
| [`IsPlaying`](menus.md#ssplayerwidget) | `SsPlayerWidget` | Whether it plays. |
| [`IsPlayingAnimation`](menus.md#its-own-movements) | `UserWidget` | Whether this one plays, or any. |
| [`IsPointInBoxWithTransform`](math.md#places-and-directions) | `KismetMathLibrary` | Whether a place is inside a box that stands somewhere, turned. `BoxExtent` is half its size. |
| [`IsPreparing`](sound.md#manacomponent) | `ManaComponent` | Whether it is still doing that. |
| [`IsReversing`](scenes.md#timelinecomponent) | `TimelineComponent` | Whether it plays, and whether backwards. |
| [`IsSimulatingPhysics`](actors.md#holding-on-to-each-other-1) | `SceneComponent` | Whether it falls and is pushed by itself. |
| [`IsValid`](system.md#objects) | `KismetSystemLibrary` | Whether there is an object, or a class. A script gets `nil` when there is none. |
| [`IsValidClass`](system.md#objects) | `KismetSystemLibrary` | Whether there is an object, or a class. A script gets `nil` when there is none. |
| [`IsValidPrimaryAssetId`](system.md#loading) | `KismetSystemLibrary` | Whether such a name is one. |
| [`IsValidSoftClassReference`](system.md#loading) | `KismetSystemLibrary` | Whether a reference names something at all. It does not have to be loaded. |
| [`IsValidSoftObjectReference`](system.md#loading) | `KismetSystemLibrary` | Whether a reference names something at all. It does not have to be loaded. |
| [`IsVisible`](actors.md#seen-or-not-1) | `SceneComponent` | Whether it is shown, and all it hangs on. |
| [`IsVisible`](menus.md#seen-or-not) | `Widget` | Whether it is shown, by that setting. |
| [`K2_AddActorLocalOffset`](actors.md#moving-it) | `Actor` | Moves or turns it on, in its own directions: `X` is forwards. |
| [`K2_AddActorLocalRotation`](actors.md#moving-it) | `Actor` | Moves or turns it on, in its own directions: `X` is forwards. |
| [`K2_AddActorLocalTransform`](actors.md#moving-it) | `Actor` | Moves or turns it on, in its own directions: `X` is forwards. |
| [`K2_AddActorWorldOffset`](actors.md#moving-it) | `Actor` | Moves it on from where it is, in the directions of the map. |
| [`K2_AddActorWorldTransform`](actors.md#moving-it) | `Actor` | Moves it on from where it is, in the directions of the map. |
| [`K2_AddLocalRotation`](actors.md#moving-it-1) | `SceneComponent` | Moves or turns it on from where it is: as seen from what it hangs on, in its own directions, or in those of the map. |
| [`K2_AddLocalTransform`](actors.md#moving-it-1) | `SceneComponent` | Moves or turns it on from where it is: as seen from what it hangs on, in its own directions, or in those of the map. |
| [`K2_AddRelativeLocation`](actors.md#moving-it-1) | `SceneComponent` | Moves or turns it on from where it is: as seen from what it hangs on, in its own directions, or in those of the map. |
| [`K2_AddRelativeRotation`](actors.md#moving-it-1) | `SceneComponent` | Moves or turns it on from where it is: as seen from what it hangs on, in its own directions, or in those of the map. |
| [`K2_AddWorldRotation`](actors.md#moving-it-1) | `SceneComponent` | Moves or turns it on from where it is: as seen from what it hangs on, in its own directions, or in those of the map. |
| [`K2_AttachToActor`](actors.md#holding-on-to-each-other) | `Actor` | Hangs it on another one, at a bone or socket of it (`SocketName`, `"None"` for its root). The three rules say what happens to place, turn and size: `"KeepRelative"` counts them from there, `"KeepWorld"` leaves it where it is, `"SnapToTarget"` puts it onto the socket. |
| [`K2_AttachToComponent`](actors.md#holding-on-to-each-other) | `Actor` | Hangs it on another one, at a bone or socket of it (`SocketName`, `"None"` for its root). The three rules say what happens to place, turn and size: `"KeepRelative"` counts them from there, `"KeepWorld"` leaves it where it is, `"SnapToTarget"` puts it onto the socket. |
| [`K2_AttachToComponent`](actors.md#holding-on-to-each-other-1) | `SceneComponent` | Hangs it on another part. The rules are those of the [actor's](actors.md#actor). |
| [`K2_CopyMaterialInstanceParameters`](look.md#materialinstancedynamic) | `MaterialInstanceDynamic` | Takes all of them from another material. |
| [`K2_DestroyActor`](actors.md#seen-or-not) | `Actor` | Removes it from the map for good. |
| [`K2_DestroyComponent`](actors.md#actorcomponent) | `ActorComponent` | Removes it from its actor. `Object` is who asks: the actor itself. |
| [`K2_DetachFromActor`](actors.md#holding-on-to-each-other) | `Actor` | Lets go. The three rules are `"KeepWorld"` to leave it where it is. |
| [`K2_DetachFromComponent`](actors.md#holding-on-to-each-other-1) | `SceneComponent` | Lets go. |
| [`K2_GetActorLocation`](actors.md#where-it-is) | `Actor` | Its place on the map, in centimetres. |
| [`K2_GetActorRotation`](actors.md#where-it-is) | `Actor` | How it is turned. |
| [`K2_GetComponentLocation`](actors.md#where-it-is-1) | `SceneComponent` | Its place, turn and size on the map; the last one is all three. |
| [`K2_GetComponentRotation`](actors.md#where-it-is-1) | `SceneComponent` | Its place, turn and size on the map; the last one is all three. |
| [`K2_GetComponentsByClass`](actors.md#its-parts) | `Actor` | All of a class, those of them with a word, or all that promise a set of functions. |
| [`K2_GetComponentScale`](actors.md#where-it-is-1) | `SceneComponent` | Its place, turn and size on the map; the last one is all three. |
| [`K2_GetComponentToWorld`](actors.md#where-it-is-1) | `SceneComponent` | Its place, turn and size on the map; the last one is all three. |
| [`K2_GetPawn`](actors.md#controller) | `Controller` | The figure it moves. |
| [`K2_GetRootComponent`](actors.md#its-parts) | `Actor` | Its first component. |
| [`K2_GetScalarParameterValue`](look.md#materialinstancedynamic) | `MaterialInstanceDynamic` | What it has now. For a name it does not have: 0, or no picture. |
| [`K2_GetTextureParameterValue`](look.md#materialinstancedynamic) | `MaterialInstanceDynamic` | What it has now. For a name it does not have: 0, or no picture. |
| [`K2_GetVectorParameterValue`](look.md#materialinstancedynamic) | `MaterialInstanceDynamic` | What it has now. For a name it does not have: 0, or no picture. |
| [`K2_IsCollisionEnabled`](collision.md#what-it-is-for-others) | `PrimitiveComponent` | Whether any of it is on. |
| [`K2_LineTraceComponent`](collision.md#what-it-touches) | `PrimitiveComponent` | Whether a line or ball meets this one part, whatever else is there. |
| [`K2_SetActorLocation`](actors.md#moving-it) | `Actor` | Puts it at a place, turns it, or both. The first, third and fourth tell whether it could. Something that is not *movable* stays where it is. |
| [`K2_SetActorLocationAndRotation`](actors.md#moving-it) | `Actor` | Puts it at a place, turns it, or both. The first, third and fourth tell whether it could. Something that is not *movable* stays where it is. |
| [`K2_SetActorRelativeLocation`](actors.md#moving-it) | `Actor` | Its place, as seen from what it hangs on. |
| [`K2_SetActorRelativeRotation`](actors.md#moving-it) | `Actor` | Its place, as seen from what it hangs on. |
| [`K2_SetActorRelativeTransform`](actors.md#moving-it) | `Actor` | Its place, as seen from what it hangs on. |
| [`K2_SetActorRotation`](actors.md#moving-it) | `Actor` | Puts it at a place, turns it, or both. The first, third and fourth tell whether it could. Something that is not *movable* stays where it is. |
| [`K2_SetActorTransform`](actors.md#moving-it) | `Actor` | Puts it at a place, turns it, or both. The first, third and fourth tell whether it could. Something that is not *movable* stays where it is. |
| [`K2_SetRelativeLocation`](actors.md#moving-it-1) | `SceneComponent` | The same, as seen from what it hangs on. |
| [`K2_SetRelativeLocationAndRotation`](actors.md#moving-it-1) | `SceneComponent` | The same, as seen from what it hangs on. |
| [`K2_SetRelativeRotation`](actors.md#moving-it-1) | `SceneComponent` | The same, as seen from what it hangs on. |
| [`K2_SetRelativeTransform`](actors.md#moving-it-1) | `SceneComponent` | The same, as seen from what it hangs on. |
| [`K2_SetText`](look.md#textrendercomponent) | `TextRenderComponent` | What it says. |
| [`K2_SetTimerDelegate`](system.md#waiting) | `KismetSystemLibrary` | Calls a Blueprint's function after a time, or again and again. |
| [`K2_SetWorldLocation`](actors.md#moving-it-1) | `SceneComponent` | Its place, turn or size on the map. |
| [`K2_SetWorldLocationAndRotation`](actors.md#moving-it-1) | `SceneComponent` | Its place, turn or size on the map. |
| [`K2_SetWorldRotation`](actors.md#moving-it-1) | `SceneComponent` | Its place, turn or size on the map. |
| [`K2_SetWorldTransform`](actors.md#moving-it-1) | `SceneComponent` | Its place, turn or size on the map. |
| [`K2_SphereTraceComponent`](collision.md#what-it-touches) | `PrimitiveComponent` | Whether a line or ball meets this one part, whatever else is there. |
| [`Key_GetDisplayName`](input.md#kismetinputlibrary) | `KismetInputLibrary` | Its name for the player: `Space Bar`. |
| [`Key_IsAnalog`](input.md#kismetinputlibrary) | `KismetInputLibrary` | Whether it is a stick or trigger, which can be pushed a little. |
| [`Key_IsGamepadKey`](input.md#kismetinputlibrary) | `KismetInputLibrary` | Where it is. |
| [`Key_IsKeyboardKey`](input.md#kismetinputlibrary) | `KismetInputLibrary` | Where it is. |
| [`Key_IsMouseButton`](input.md#kismetinputlibrary) | `KismetInputLibrary` | Where it is. |
| [`Left`](text.md#parts-of-a-text) | `KismetStringLibrary` | So many letters from the start, or from the end. |
| [`LeftChop`](text.md#parts-of-a-text) | `KismetStringLibrary` | Without so many at the end, or without so many at the start. |
| [`LeftPad`](text.md#parts-of-a-text) | `KismetStringLibrary` | Fills it with spaces in front up to a length. |
| [`Len`](text.md#parts-of-a-text) | `KismetStringLibrary` | How many letters it has. Lua's `#text` counts bytes, and a Japanese letter has three of them; `utf8.len(text)` counts letters. |
| [`Lerp`](math.md#movement-that-eases) | `KismetMathLibrary` | The mix of `A` and `B`: `Alpha` 0 is all `A`, 0.5 the middle, 1 all `B`. |
| [`Less_ByteByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`Less_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`Less_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`LessEqual_ByteByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`LessEqual_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`LessEqual_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a < b`, `a <= b`, `a > b`, `a >= b`. |
| [`LessLess_VectorRotator`](math.md#places-and-directions) | `KismetMathLibrary` | Turns it back: what is the vector, seen from something with that turn? |
| [`LinearColorLerp`](math.md#movement-that-eases) | `KismetMathLibrary` | The mix of `A` and `B`: `Alpha` 0 is all `A`, 0.5 the middle, 1 all `B`. |
| [`LinePlaneIntersection_OriginNormal`](math.md#places-and-directions) | `KismetMathLibrary` | Whether a line meets a plane, how far along the line (0 to 1), and where. |
| [`LineTraceMulti`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | Along a line, by a trace: the first thing that blocks it; or all it goes through, and the first that blocks it. |
| [`LineTraceMultiForObjects`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | Along a line, for the kinds in a list, whether they block or not. |
| [`LineTraceSingle`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | Along a line, by a trace: the first thing that blocks it; or all it goes through, and the first that blocks it. |
| [`LineTraceSingleByProfile`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | Along a line, as something with this profile would meet things. |
| [`LineTraceSingleForObjects`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | Along a line, for the kinds in a list, whether they block or not. |
| [`LoadAsset`](system.md#loading) | `KismetSystemLibrary` | The same without standing still. They tell a Blueprint when it is done, which a script cannot be told. |
| [`LoadAsset_Blocking`](system.md#loading) | `KismetSystemLibrary` | Loads an asset or a class now and gives its path, or `nil` when there is none. The game stands still for so long, so load large things while the screen is dark. Unreal lets it go again when nothing uses it. |
| [`LoadAssetClass`](system.md#loading) | `KismetSystemLibrary` | The same without standing still. They tell a Blueprint when it is done, which a script cannot be told. |
| [`LoadAtomCueSheet`](sound.md#soundatomcuesheet) | `SoundAtomCueSheet` | Makes its sounds ready. |
| [`LoadClassAsset_Blocking`](system.md#loading) | `KismetSystemLibrary` | Loads an asset or a class now and gives its path, or `nil` when there is none. The game stands still for so long, so load large things while the screen is dark. Unreal lets it go again when nothing uses it. |
| [`LoadLevelInstance`](world.md#levelstreamingdynamic) | `LevelStreamingDynamic` | Loads a map as one more part, at any place. Gives the new part and whether it worked. The game does this for the place of a fusion, for scenes in battles and for the quests in the Demon Haunt. |
| [`LoadLevelInstanceBySoftObjectPtr`](world.md#levelstreamingdynamic) | `LevelStreamingDynamic` | Loads a map as one more part, at any place. Gives the new part and whether it worked. The game does this for the place of a fusion, for scenes in battles and for the quests in the Demon Haunt. |
| [`LoadStreamLevel`](world.md#maps) | `GameplayStatics` | Loads a part of a map. A script does not wait for it; look with `IsLevelLoaded` of [`GetStreamingLevel`](world.md#gameplaystatics). |
| [`LoadStreamLevelBySoftObjectPtr`](world.md#maps) | `GameplayStatics` | Loads a part of a map. A script does not wait for it; look with `IsLevelLoaded` of [`GetStreamingLevel`](world.md#gameplaystatics). |
| [`Loop`](sound.md#manacomponent) | `ManaComponent` | Whether it starts again at its end. |
| [`MakeBox`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | A box by its lowest and its highest corner: `{ Min = …, Max = …, IsValid = 1 }`. |
| [`MakeColor`](math.md#colours) | `KismetMathLibrary` | A colour from red, green, blue and alpha, and back. |
| [`MakeLiteralBool`](system.md#values) | `KismetSystemLibrary` | Give back what they get. |
| [`MakeLiteralByte`](system.md#values) | `KismetSystemLibrary` | Give back what they get. |
| [`MakeLiteralFloat`](system.md#values) | `KismetSystemLibrary` | Give back what they get. |
| [`MakeLiteralInt`](system.md#values) | `KismetSystemLibrary` | Give back what they get. |
| [`MakeLiteralName`](system.md#values) | `KismetSystemLibrary` | Give back what they get. |
| [`MakeLiteralString`](system.md#values) | `KismetSystemLibrary` | Give back what they get. |
| [`MakeLiteralText`](system.md#values) | `KismetSystemLibrary` | Give back what they get. |
| [`MakeRandomStream`](math.md#chance) | `KismetMathLibrary` | Numbers that come in the same order each time, by a starting number. A script keeps no stream: each call would start again from the one it is given. |
| [`MakeRelativeTransform`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | The other way round: `A`, seen from `RelativeTo`. |
| [`MakeRotationFromAxes`](math.md#turns) | `KismetMathLibrary` | The turn by all three. |
| [`MakeRotator`](math.md#turns) | `KismetMathLibrary` | A turn from its three angles, and the angles of a turn. Mind the order: Roll, Pitch, Yaw. |
| [`MakeRotFromXY`](math.md#turns) | `KismetMathLibrary` | The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`. |
| [`MakeRotFromXZ`](math.md#turns) | `KismetMathLibrary` | The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`. |
| [`MakeRotFromYX`](math.md#turns) | `KismetMathLibrary` | The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`. |
| [`MakeRotFromYZ`](math.md#turns) | `KismetMathLibrary` | The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`. |
| [`MakeRotFromZ`](math.md#turns) | `KismetMathLibrary` | The turn whose top points this way. Where its front points is not said. |
| [`MakeRotFromZX`](math.md#turns) | `KismetMathLibrary` | The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`. |
| [`MakeRotFromZY`](math.md#turns) | `KismetMathLibrary` | The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`. |
| [`MakeTransform`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | One from the three, and the three from one. The second gives a Rotator. |
| [`MakeVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | A table: `{ X = 1, Y = 2, Z = 3 }`. |
| [`MakeVector2D`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | A table: `{ X = 1, Y = 2, Z = 3 }`. |
| [`MakeVector4`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | A table: `{ X = 1, Y = 2, Z = 3 }`. |
| [`Map_Add`](lists.md#blueprintmaplibrary) | `BlueprintMapLibrary` | `table.insert(list, { key, value })`, when the key is not in it yet. |
| [`Map_Clear`](lists.md#blueprintmaplibrary) | `BlueprintMapLibrary` | `list = {}`. |
| [`Map_Contains`](lists.md#blueprintmaplibrary) | `BlueprintMapLibrary` | `map_of(list)[key] ~= nil`. |
| [`Map_Find`](lists.md#blueprintmaplibrary) | `BlueprintMapLibrary` | `map_of(list)[key]`. |
| [`Map_Keys`](lists.md#blueprintmaplibrary) | `BlueprintMapLibrary` | `for _, pair in ipairs(list) do … pair[1], pair[2] … end`. |
| [`Map_Length`](lists.md#blueprintmaplibrary) | `BlueprintMapLibrary` | `#list`. |
| [`Map_Remove`](lists.md#blueprintmaplibrary) | `BlueprintMapLibrary` | Go through the list and `table.remove` the pair with this key. |
| [`Map_Values`](lists.md#blueprintmaplibrary) | `BlueprintMapLibrary` | `for _, pair in ipairs(list) do … pair[1], pair[2] … end`. |
| [`MapRangeClamped`](math.md#movement-that-eases) | `KismetMathLibrary` | Where `Value` lies between `InRangeA` and `InRangeB`, laid on the range from `OutRangeA` to `OutRangeB`: `MapRangeClamped(5, 0, 10, 0, 1)` is 0.5. What lies outside gives the nearer end. |
| [`MapRangeUnclamped`](math.md#movement-that-eases) | `KismetMathLibrary` | The same, but a value outside goes on in a straight line. |
| [`MarkBit`](system.md#kismetnodehelperlibrary) | `KismetNodeHelperLibrary` | What a Blueprint uses to choose each way once before one comes again. |
| [`MarkPropertyDirtyFromRepIndex`](system.md#netpushmodelhelpers) | `NetPushModelHelpers` | Tells the network that a value changed. This game has none. |
| [`MatchesWildcard`](text.md#looking-into-a-text) | `KismetStringLibrary` | Whether it fits a pattern in which `*` stands for anything and `?` for one letter. |
| [`Max`](math.md#rounding-and-limits) | `KismetMathLibrary` | The larger or the smaller one: Lua's `math.max` and `math.min`. |
| [`MaxOfFloatArray`](math.md#rounding-and-limits) | `KismetMathLibrary` | The place of the largest or smallest number in a list, counted from 0, and the number. |
| [`Mid`](text.md#parts-of-a-text) | `KismetStringLibrary` | `Count` letters from the place `Start`. |
| [`Min`](math.md#rounding-and-limits) | `KismetMathLibrary` | The larger or the smaller one: Lua's `math.max` and `math.min`. |
| [`MinOfFloatArray`](math.md#rounding-and-limits) | `KismetMathLibrary` | The place of the largest or smallest number in a list, counted from 0, and the number. |
| [`MinOfIntArray`](math.md#rounding-and-limits) | `KismetMathLibrary` | The place of the largest or smallest number in a list, counted from 0, and the number. |
| [`Montage_GetCurrentSection`](meshes.md#montages) | `AnimInstance` | The name of the section it is in. |
| [`Montage_GetPlayRate`](meshes.md#montages) | `AnimInstance` | How fast it plays. |
| [`Montage_GetPosition`](meshes.md#montages) | `AnimInstance` | Where in it, in seconds. |
| [`Montage_IsActive`](meshes.md#montages) | `AnimInstance` | Whether it plays; whether it is there and has not begun to fade out; whether any plays. |
| [`Montage_IsPlaying`](meshes.md#montages) | `AnimInstance` | Whether it plays; whether it is there and has not begun to fade out; whether any plays. |
| [`Montage_Pause`](meshes.md#montages) | `AnimInstance` | Stops it where it is, and lets it go on. |
| [`Montage_Play`](meshes.md#montages) | `AnimInstance` | Plays one. Gives how long it is, 0 when it could not. `ReturnValueType` is `"MontageLength"`; `bStopAllMontages` ends the others. |
| [`Montage_Resume`](meshes.md#montages) | `AnimInstance` | Stops it where it is, and lets it go on. |
| [`Montage_SetPosition`](meshes.md#montages) | `AnimInstance` | Where in it, in seconds. |
| [`Montage_Stop`](meshes.md#montages) | `AnimInstance` | Ends it, fading out for so many seconds. |
| [`Multiply_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0. |
| [`Multiply_IntFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0. |
| [`Multiply_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0. |
| [`Multiply_LinearColorFloat`](math.md#colours) | `KismetMathLibrary` | Each part by itself. |
| [`Multiply_LinearColorLinearColor`](math.md#colours) | `KismetMathLibrary` | Each part by itself. |
| [`Multiply_RotatorFloat`](math.md#turns) | `KismetMathLibrary` | The turn with its three angles multiplied. |
| [`Multiply_Vector2DFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | The same with two numbers. |
| [`Multiply_Vector2DVector2D`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | The same with two numbers. |
| [`Multiply_VectorFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`. |
| [`Multiply_VectorInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`. |
| [`Multiply_VectorVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`. |
| [`MultiplyMultiply_FloatFloat`](math.md#rounding-and-limits) | `KismetMathLibrary` | `a * a`, `math.sqrt(a)` and `a ^ b`. |
| [`NearlyEqual_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Whether two are the same but for a small difference, `ErrorTolerance`. |
| [`NearlyEqual_TransformTransform`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Whether two are the same but for a small difference, `ErrorTolerance`. |
| [`NegateRotator`](math.md#turns) | `KismetMathLibrary` | The turn that undoes this one. |
| [`NegateVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | The opposite direction: `{ X = -a.X, Y = -a.Y, Z = -a.Z }`. |
| [`Normal`](math.md#places-and-directions) | `KismetMathLibrary` | The same direction with length 1. A vector shorter than `Tolerance` gives 0. |
| [`Normal2D`](math.md#places-and-directions) | `KismetMathLibrary` | The same direction with length 1. A vector shorter than `Tolerance` gives 0. |
| [`NormalizeAxis`](math.md#turns) | `KismetMathLibrary` | An angle as one from -180 to 180: 270 is -90. |
| [`NormalizedDeltaRotator`](math.md#turns) | `KismetMathLibrary` | How far to turn from `B` to `A`, each angle from -180 to 180. |
| [`NormalSafe2D`](math.md#places-and-directions) | `KismetMathLibrary` | The same direction with length 1. A vector shorter than `Tolerance` gives 0. |
| [`Not_Int`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | The bits of whole numbers: `a & b`, `a \| b`, `a ~ b`, `~a`. |
| [`Not_PreBool`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`. |
| [`NotEqual_BoolBool`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a ~= b`. |
| [`NotEqual_ByteByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a ~= b`. |
| [`NotEqual_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a ~= b`. |
| [`NotEqual_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a ~= b`. |
| [`NotEqual_NameName`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a ~= b`. |
| [`NotEqual_ObjectObject`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a ~= b`. |
| [`NotEqual_RotatorRotator`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Whether they differ by more than that. |
| [`NotEqual_StriStri`](text.md#looking-into-a-text) | `KismetStringLibrary` | The same, with capital and small letters alike. |
| [`NotEqual_StrStr`](text.md#looking-into-a-text) | `KismetStringLibrary` | `a == b` and `a ~= b`. |
| [`NotEqual_TextText`](text.md#kismettextlibrary) | `KismetTextLibrary` | Whether two texts read the same, or not. |
| [`NotEqual_Vector4Vector4`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Whether they differ by more than that. |
| [`NotEqual_VectorVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Whether they differ by more than that. |
| [`Now`](math.md#date-and-time) | `KismetMathLibrary` | The computer's date and time, as text: `2026.12.23-15.44.39`. |
| [`OpenLevel`](world.md#maps) | `GameplayStatics` | Leaves this map for another one and forgets everything on it. The game does it between the title and the maps. |
| [`OpenSource`](sound.md#mediaplayer) | `MediaPlayer` | Opens a film. The game does this once. |
| [`Or_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | The bits of whole numbers: `a & b`, `a \| b`, `a ~ b`, `~a`. |
| [`OverrideAnimationData`](meshes.md#playing-one-animation) | `SkeletalMeshComponent` | The same with place and speed at once. |
| [`ParseIntoArray`](text.md#parts-of-a-text) | `KismetStringLibrary` | The parts between a mark, as a list. `CullEmptyStrings` leaves out empty ones. |
| [`Pause`](sound.md#atomcomponent) | `AtomComponent` | Stops it with `true`, lets it go on with `false`; whether it is stopped. |
| [`Pause`](sound.md#manacomponent) | `ManaComponent` | Stops it with `true`, lets it go on with `false`; whether it is stopped. |
| [`Pause`](scenes.md#moviescenesequenceplayer) | `MovieSceneSequencePlayer` | Stops it where it is. |
| [`Pause`](menus.md#ssplayerwidget) | `SsPlayerWidget` | Stops it where it is, and lets it go on. |
| [`PauseAnimation`](menus.md#its-own-movements) | `UserWidget` | Stops it there and gives the second, from which `PlayAnimation` can go on. |
| [`Percent_ByteByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a % b`, the rest of a division. Below 0, Unreal's rest is below 0 too and Lua's is not. |
| [`Percent_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a % b`, the rest of a division. Below 0, Unreal's rest is below 0 too and Lua's is not. |
| [`Percent_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a % b`, the rest of a division. Below 0, Unreal's rest is below 0 too and Lua's is not. |
| [`Play`](sound.md#atomcomponent) | `AtomComponent` | Plays its sound from a second on. |
| [`Play`](sound.md#manacomponent) | `ManaComponent` | Starts and ends it. |
| [`Play`](meshes.md#playing-one-animation) | `SkeletalMeshComponent` | The same in steps: which one, begin, stop. |
| [`Play`](scenes.md#timelinecomponent) | `TimelineComponent` | Plays it from the start, or from where it is. |
| [`Play`](scenes.md#moviescenesequenceplayer) | `MovieSceneSequencePlayer` | Plays it from where it is. |
| [`Play`](menus.md#ssplayerwidget) | `SsPlayerWidget` | Starts one from a frame. `LoopCount` 0 plays it for ever, 1 once; a `PlayRate` below 0 plays it backwards; `bRoundTrip` true goes there and back. |
| [`PlayAnimation`](meshes.md#playing-one-animation) | `SkeletalMeshComponent` | Plays an animation, once or again and again. |
| [`PlayAnimation`](menus.md#its-own-movements) | `UserWidget` | Plays one. `NumLoopsToPlay` 0 is for ever, `PlayMode` `"Forward"`, `"Reverse"` or `"PingPong"`. |
| [`PlayByIndex`](menus.md#ssplayerwidget) | `SsPlayerWidget` | The same by the numbers of pack and animation. |
| [`PlayFromStart`](scenes.md#timelinecomponent) | `TimelineComponent` | Plays it from the start, or from where it is. |
| [`PlayLooping`](scenes.md#moviescenesequenceplayer) | `MovieSceneSequencePlayer` | The same so many times more; -1 is for ever. |
| [`PlaySoundAtLocation`](sound.md#atomstatics) | `AtomStatics` | The same without giving one, so it cannot be stopped. |
| [`PlaySoundForAnimNotify`](sound.md#atomstatics) | `AtomStatics` | The same for a mark in an animation. `bFollow` lets it move along. |
| [`PlayWorldCameraShake`](world.md#the-picture) | `GameplayStatics` | Shakes the camera of whoever is near enough: fully up to `InnerRadius`, not at all from `OuterRadius` on. |
| [`PointerEvent_GetWheelDelta`](input.md#what-a-menu-gets) | `KismetInputLibrary` | How far the wheel turned; above 0 away from you. |
| [`PointerEvent_IsMouseButtonDown`](input.md#what-a-menu-gets) | `KismetInputLibrary` | Whether a mouse button was held. |
| [`Possess`](actors.md#controller) | `Controller` | Takes another figure. The game has its own way for that, [`smtvv.player_manager`](../player_manager.md). |
| [`Prepare`](sound.md#manacomponent) | `ManaComponent` | Gets a film ready, so it can start at once; the second takes one of its list. |
| [`PreparePlaylistIndex`](sound.md#manacomponent) | `ManaComponent` | Gets a film ready, so it can start at once; the second takes one of its list. |
| [`PrintString`](system.md#nothing-happens) | `KismetSystemLibrary` | Write onto the screen while the game is being made. The finished game does nothing. A script writes with `infinifusion.log`. |
| [`PrintText`](system.md#nothing-happens) | `KismetSystemLibrary` | Write onto the screen while the game is being made. The finished game does nothing. A script writes with `infinifusion.log`. |
| [`PrintWarning`](system.md#nothing-happens) | `KismetSystemLibrary` | Write onto the screen while the game is being made. The finished game does nothing. A script writes with `infinifusion.log`. |
| [`ProjectPointOnToPlane`](math.md#places-and-directions) | `KismetMathLibrary` | The nearest place on a plane, which is given by one of its places and the direction that stands on it. |
| [`ProjectVectorOnToPlane`](math.md#places-and-directions) | `KismetMathLibrary` | What is left of a direction along a plane. |
| [`ProjectWorldLocationToScreen`](camera.md#playercontroller) | `PlayerController` | Where on the screen a place of the map is; false when it is behind the camera. |
| [`ProjectWorldLocationToWidgetPosition`](menus.md#widgetlayoutlibrary) | `WidgetLayoutLibrary` | Where in a menu a place of the map is; false when it is behind the camera. For a name above a head. |
| [`ProjectWorldToScreen`](world.md#the-picture) | `GameplayStatics` | Where on the screen a place of the map is, in points from the top left corner; false when it is behind the camera. For a menu, [`ProjectWorldLocationToWidgetPosition`](menus.md) is the better one. |
| [`QuitGame`](system.md#the-game) | `KismetSystemLibrary` | Ends the game. Nothing is saved. |
| [`RadiansToDegrees`](math.md#angles) | `KismetMathLibrary` | Lua's `math.deg`. |
| [`RandomBool`](math.md#chance) | `KismetMathLibrary` | True half of the time. |
| [`RandomBoolWithWeight`](math.md#chance) | `KismetMathLibrary` | True so often: 0.3 is 30%. |
| [`RandomFloat`](math.md#chance) | `KismetMathLibrary` | A number from 0 to 1. |
| [`RandomFloatInRange`](math.md#chance) | `KismetMathLibrary` | A number between the two. |
| [`RandomFloatInRangeFromStream`](math.md#chance) | `KismetMathLibrary` | Numbers that come in the same order each time, by a starting number. A script keeps no stream: each call would start again from the one it is given. |
| [`RandomInteger`](math.md#chance) | `KismetMathLibrary` | A whole number from 0 to `Max` - 1. 0 for a `Max` of 0. |
| [`RandomIntegerInRange`](math.md#chance) | `KismetMathLibrary` | A whole number from `Min` to `Max`, both included. |
| [`RandomPointInBoundingBox`](math.md#chance) | `KismetMathLibrary` | A place in a box. `Origin` is its middle, `BoxExtent` half its size. |
| [`RandomUnitVector`](math.md#chance) | `KismetMathLibrary` | A direction by chance. |
| [`REase`](math.md#movement-that-eases) | `KismetMathLibrary` | Like `Lerp`, but not evenly: `EasingFunc` gives the curve, such as `"SinusoidalInOut"`, `"EaseOut"` or `"ExpoIn"`. *In* starts slowly, *Out* ends slowly. `BlendExp` is how strong `"EaseIn"`, `"EaseOut"` and `"EaseInOut"` are (2 is usual); `Steps` counts only for `"Step"`. |
| [`RecaptureSky`](look.md#skylightcomponent) | `SkyLightComponent` | Takes the light anew from the sky that is there. It is slow. |
| [`ReceiveActorBeginOverlap`](actors.md#what-the-engine-calls) | `Actor` | Another actor begins to touch it. |
| [`ReceiveBeginPlay`](actors.md#what-the-engine-calls) | `Actor` | It begins to live. |
| [`ReceiveBeginPlay`](actors.md#actorcomponent) | `ActorComponent` | What the engine calls: it begins to live, one frame, it goes. A mod only watches them. |
| [`Received_NotifyBegin`](meshes.md#animnotifystate) | `AnimNotifyState` | What the engine calls as an animation reaches its begin and its end. A mod only watches them. |
| [`Received_NotifyEnd`](meshes.md#animnotifystate) | `AnimNotifyState` | What the engine calls as an animation reaches its begin and its end. A mod only watches them. |
| [`ReceiveEndPlay`](actors.md#what-the-engine-calls) | `Actor` | It goes; `EndPlayReason` says why. |
| [`ReceiveEndPlay`](actors.md#actorcomponent) | `ActorComponent` | What the engine calls: it begins to live, one frame, it goes. A mod only watches them. |
| [`ReceivePossessed`](actors.md#pawn) | `Pawn` | What the engine calls when somebody begins or stops moving it. A mod only watches them. |
| [`ReceiveTick`](actors.md#what-the-engine-calls) | `Actor` | One frame. `DeltaSeconds` is how long. |
| [`ReceiveTick`](actors.md#actorcomponent) | `ActorComponent` | What the engine calls: it begins to live, one frame, it goes. A mod only watches them. |
| [`ReceiveUnpossessed`](actors.md#pawn) | `Pawn` | What the engine calls when somebody begins or stops moving it. A mod only watches them. |
| [`RemoveBlendable`](camera.md#cameracomponent) | `CameraComponent` | Lays a material over its picture, or takes it away. |
| [`RemoveChild`](menus.md#panelwidget) | `PanelWidget` | Takes out one, or all. |
| [`RemoveFromParent`](menus.md#seen-or-not) | `Widget` | Takes it out of its panel or from the screen. |
| [`RemoveMaterialReplacementAll`](menus.md#ssplayerwidget) | `SsPlayerWidget` | Takes back what was replaced part by part. |
| [`RemoveSplinePoint`](splines.md#changing-it) | `SplineComponent` | Takes away one, or all. |
| [`RemoveTickPrerequisiteActor`](actors.md#its-own-time) | `Actor` | Does its work after another one did, so it sees where that one is now. |
| [`Replace`](text.md#looking-into-a-text) | `KismetStringLibrary` | Puts one text in the place of another, everywhere. |
| [`RequestRender`](menus.md#retainerbox) | `RetainerBox` | Paints it anew. |
| [`ResetDynamics`](meshes.md#animinstance) | `AnimInstance` | Puts hair and cloth back where they hang by themselves, as after a jump to another place. |
| [`ResetRelativeTransform`](actors.md#moving-it-1) | `SceneComponent` | Back onto what it hangs on: no distance, not turned, size 1. |
| [`Resume`](menus.md#ssplayerwidget) | `SsPlayerWidget` | Stops it where it is, and lets it go on. |
| [`RetriggerableDelay`](system.md#waiting) | `KismetSystemLibrary` | Waits, in a Blueprint. The second begins again when it is asked once more. |
| [`reverse`](scenes.md#timelinecomponent) | `TimelineComponent` | Plays it backwards from its end, or from where it is. |
| [`ReverseFromEnd`](scenes.md#timelinecomponent) | `TimelineComponent` | Plays it backwards from its end, or from where it is. |
| [`Right`](text.md#parts-of-a-text) | `KismetStringLibrary` | So many letters from the start, or from the end. |
| [`RightChop`](text.md#parts-of-a-text) | `KismetStringLibrary` | Without so many at the end, or without so many at the start. |
| [`RInterpTo`](math.md#movement-that-eases) | `KismetMathLibrary` | Goes from `Current` towards `target`: fast while far away, slower as it comes near. `InterpSpeed` 5 is nearly there after a second, 10 after half of one. 0 jumps to the target. |
| [`RInterpTo_Constant`](math.md#movement-that-eases) | `KismetMathLibrary` | The same at an even pace: `InterpSpeed` is how much it moves in a second, in units or degrees. |
| [`RLerp`](math.md#movement-that-eases) | `KismetMathLibrary` | The same for two turns. With `bShortestPath` it takes the shorter way round. |
| [`RotateAngleAxis`](math.md#places-and-directions) | `KismetMathLibrary` | Turns a vector by `AngleDeg` degrees around `Axis`. |
| [`RotatorFromAxisAndAngle`](math.md#turns) | `KismetMathLibrary` | The turn by so many degrees around an axis. |
| [`Round`](math.md#rounding-and-limits) | `KismetMathLibrary` | The nearest whole number. |
| [`SeekToPosition`](sound.md#manacomponent) | `ManaComponent` | Goes to a frame. |
| [`SelectClass`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | One of two: `pick and a or b`. |
| [`SelectColor`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | One of two: `pick and a or b`. |
| [`SelectFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | One of two: `pick and a or b`. |
| [`SelectInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | One of two: `pick and a or b`. |
| [`SelectRotator`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | One of two: `pick and a or b`. |
| [`SelectString`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | One of two: `pick and a or b`. |
| [`SelectTransform`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | One of two: `pick and a or b`. |
| [`SelectVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | One of two: `pick and a or b`. |
| [`Set2D`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | A table: `{ X = 1, Y = 2, Z = 3 }`. |
| [`SetActive`](actors.md#actorcomponent) | `ActorComponent` | Switches it on or off, or tells which. For a particle effect that starts and ends it; many other parts do not care. `bReset` true starts anew what is already on. |
| [`SetActorEnableCollision`](actors.md#seen-or-not) | `Actor` | Whether it can be touched and stands in the way. |
| [`SetActorHiddenInGame`](actors.md#seen-or-not) | `Actor` | Hides it, or shows it again. What is hidden can still be touched. |
| [`SetActorParameter`](look.md#fxsystemcomponent) | `FXSystemComponent` | A number, a place, a colour or an actor the effect asks for by name. |
| [`SetActorScale3D`](actors.md#moving-it) | `Actor` | Its size. |
| [`SetActorTickEnabled`](actors.md#its-own-time) | `Actor` | Whether it does its work in each frame. Off, it stands still but stays. |
| [`SetActorTickInterval`](actors.md#its-own-time) | `Actor` | How many seconds between two times; 0 is each frame. |
| [`SetAisacByName`](sound.md#atomcomponent) | `AtomComponent` | Turns one of the knobs the makers gave the sound, such as a filter. |
| [`SetAlignment`](menus.md#canvaspanelslot) | `CanvasPanelSlot` | Which point of it lies at the place: `{ X = 0.5, Y = 0.5 }` is its middle. |
| [`SetAlignmentInViewport`](menus.md#on-the-screen) | `UserWidget` | Where it is, and which point of it is there: `{ X = 0.5, Y = 0.5 }` is its middle. |
| [`SetAnchors`](menus.md#canvaspanelslot) | `CanvasPanelSlot` | From where in the panel its place counts: `{ Minimum = { X = 1, Y = 0 }, Maximum = { X = 1, Y = 0 } }` is the top right corner. Two different points stretch it between them. |
| [`SetAnimation`](meshes.md#playing-one-animation) | `SkeletalMeshComponent` | The same in steps: which one, begin, stop. |
| [`SetAnimationMode`](meshes.md#playing-one-animation) | `SkeletalMeshComponent` | Who moves the figure: `"AnimationBlueprint"` its Blueprint, `"AnimationSingleNode"` the one animation. |
| [`SetAnimClass`](meshes.md#its-blueprint-for-animations) | `SkeletalMeshComponent` | Another Blueprint for its animations. |
| [`SetArrayPropertyByName`](lists.md#kismetarraylibrary) | `KismetArrayLibrary` | Sets a list of an object: [`unreal.object`](../../REFERENCE.md#unrealobject). |
| [`SetAttenuationRadius`](look.md#locallightcomponent) | `LocalLightComponent` | How far it shines. |
| [`SetAutoSize`](menus.md#canvaspanelslot) | `CanvasPanelSlot` | As large as it wants to be; `SetSize` then does nothing. |
| [`SetBloomMaxBrightness`](look.md#lightcomponent) | `LightComponent` | The glow around it: how strong, from which brightness on, its colour, and its limit. |
| [`SetBloomScale`](look.md#lightcomponent) | `LightComponent` | The glow around it: how strong, from which brightness on, its colour, and its limit. |
| [`SetBloomThreshold`](look.md#lightcomponent) | `LightComponent` | The glow around it: how strong, from which brightness on, its colour, and its limit. |
| [`SetBloomTint`](look.md#lightcomponent) | `LightComponent` | The glow around it: how strong, from which brightness on, its colour, and its limit. |
| [`SetBlurStrength`](menus.md#backgroundblur) | `BackgroundBlur` | How much: 0 is not at all. |
| [`SetBoolPropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetBoundsScale`](look.md#primitivecomponent) | `PrimitiveComponent` | How large the box is by which Unreal decides whether it is on the screen. Larger, when something vanishes too early at the edge. |
| [`SetBoxExtent`](collision.md#boxcomponent) | `BoxComponent` | Half its size, before its own scale. |
| [`SetBrush`](menus.md#image) | `Image` | All at once: picture, size and colour. |
| [`SetBrushColor`](menus.md#border) | `Border` | Its own colour. |
| [`SetBrushFromMaterial`](menus.md#image) | `Image` | A material instead of a picture. |
| [`SetBrushFromTexture`](menus.md#image) | `Image` | Another picture. `bMatchSize` true takes its size too. |
| [`SetBrushSize`](menus.md#image) | `Image` | Its size. |
| [`SetBytePropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetCanSlateTick`](menus.md#ssplayerwidget) | `SsPlayerWidget` | By its name and use, whether it does that by itself. |
| [`SetCapsuleHalfHeight`](collision.md#capsulecomponent) | `CapsuleComponent` | How thick it is, and how high from its middle. |
| [`SetCapsuleRadius`](collision.md#capsulecomponent) | `CapsuleComponent` | How thick it is, and how high from its middle. |
| [`SetCapsuleSize`](collision.md#capsulecomponent) | `CapsuleComponent` | How thick it is, and how high from its middle. |
| [`SetCastOnlyStaticMesh`](look.md#decalcomponent) | `DecalComponent` | Something of this game's own Unreal; by its name, whether it is painted only onto meshes without bones. |
| [`SetCastShadow`](look.md#primitivecomponent) | `PrimitiveComponent` | Whether it throws a shadow. |
| [`SetCastShadows`](look.md#lightcomponentbase) | `LightComponentBase` | Whether it throws shadows. |
| [`SetChildActorClass`](actors.md#childactorcomponent) | `ChildActorComponent` | Puts another kind of actor there. |
| [`SetClassPropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetClosedLoop`](splines.md#changing-it) | `SplineComponent` | Whether its end goes back to its start. |
| [`SetCollisionEnabled`](collision.md#what-it-is-for-others) | `PrimitiveComponent` | `"NoCollision"` nothing, `"QueryOnly"` traces and touching, `"PhysicsOnly"` only physics, `"QueryAndPhysics"` all. |
| [`SetCollisionObjectType`](collision.md#what-it-is-for-others) | `PrimitiveComponent` | Its kind. |
| [`SetCollisionProfileName`](collision.md#what-it-is-for-others) | `PrimitiveComponent` | Its profile. A part whose answers were changed one by one has `Custom`. |
| [`SetCollisionResponseToAllChannels`](collision.md#what-it-is-for-others) | `PrimitiveComponent` | Its answer to a kind or trace, or to all: `"ECR_Ignore"`, `"ECR_Overlap"` or `"ECR_Block"`. |
| [`SetCollisionResponseToChannel`](collision.md#what-it-is-for-others) | `PrimitiveComponent` | Its answer to a kind or trace, or to all: `"ECR_Ignore"`, `"ECR_Overlap"` or `"ECR_Block"`. |
| [`SetColorAndOpacity`](menus.md#atrichtext) | `AtRichText` | Its colour, and how solid it is. |
| [`SetColorAndOpacity`](menus.md#image) | `Image` | The colour it is painted over with, and how solid it is. |
| [`SetColorAndOpacity`](menus.md#textblock) | `TextBlock` | Its colour: `{ SpecifiedColor = { R = 1, G = 1, B = 1, A = 1 } }`. |
| [`SetColorAndOpacity`](menus.md#on-the-screen) | `UserWidget` | Paints all of it over with a colour, and how solid it is. |
| [`SetColorParameter`](look.md#fxsystemcomponent) | `FXSystemComponent` | A number, a place, a colour or an actor the effect asks for by name. |
| [`SetComponentTickEnabled`](actors.md#actorcomponent) | `ActorComponent` | Whether it does its work in each frame. |
| [`SetComponentTickInterval`](actors.md#actorcomponent) | `ActorComponent` | How many seconds between two times. |
| [`SetContentColorAndOpacity`](menus.md#border) | `Border` | The colour of what is in it. |
| [`SetControlRotation`](actors.md#controller) | `Controller` | Which way it looks; for the player that is the camera's turn on the map. |
| [`SetCubemap`](look.md#skylightcomponent) | `SkyLightComponent` | The picture of a sky it takes its light from. |
| [`SetCullDistance`](look.md#primitivecomponent) | `PrimitiveComponent` | From how far away it is no longer shown; 0 is never. |
| [`SetCurrentAssetGroupCulture`](text.md#kismetinternationalizationlibrary) | `KismetInternationalizationLibrary` | Gives a group of assets a language of its own; the game has the groups `Voice` and `Movie`, in `ja` or `en`. `SaveToConfig` keeps it for the next start. |
| [`SetDecalMaterial`](look.md#decalcomponent) | `DecalComponent` | Its material. |
| [`SetDefaultLightColor`](look.md#atmosphericfogcomponent) | `AtmosphericFogComponent` | The colour of its sun when there is no sun on the map. |
| [`SetDestructibleMesh`](collision.md#destructiblecomponent) | `DestructibleComponent` | The mesh and its pieces. |
| [`SetDirectionalInscatteringColor`](look.md#exponentialheightfogcomponent) | `ExponentialHeightFogComponent` | The glow in it around the sun: its colour, how small it is, and from how far away. |
| [`SetDirectionalInscatteringExponent`](look.md#exponentialheightfogcomponent) | `ExponentialHeightFogComponent` | The glow in it around the sun: its colour, how small it is, and from how far away. |
| [`SetDirectionalInscatteringStartDistance`](look.md#exponentialheightfogcomponent) | `ExponentialHeightFogComponent` | The glow in it around the sun: its colour, how small it is, and from how far away. |
| [`SetDynamicResolutionEnabled`](world.md#gameusersettings) | `GameUserSettings` | Whether the game may lower its resolution when it gets slow. |
| [`SetEffectMaterial`](menus.md#retainerbox) | `RetainerBox` | The material that picture goes through. |
| [`SetEnableGravity`](collision.md#falling-and-being-pushed) | `PrimitiveComponent` | Whether it falls. |
| [`SetEndRoll`](splines.md#splinemeshcomponent) | `SplineMeshComponent` | How far it is turned around the line at both ends, in radians. |
| [`SetFadeOut`](look.md#decalcomponent) | `DecalComponent` | Lets it fade after `StartDelay` seconds, for `Duration` seconds. `DestroyOwnerAfterFade` then removes its actor. |
| [`SetFieldOfView`](camera.md#cameracomponent) | `CameraComponent` | How wide it sees, in degrees. The game sets that of the player's camera itself in each frame. |
| [`SetFlipbook`](meshes.md#paperflipbookcomponent) | `PaperFlipbookComponent` | Another row of pictures. |
| [`SetFloatCurve`](scenes.md#timelinecomponent) | `TimelineComponent` | Another curve for one of its tracks, by the track's name. |
| [`SetFloatParameter`](look.md#fxsystemcomponent) | `FXSystemComponent` | A number, a place, a colour or an actor the effect asks for by name. |
| [`SetFloatPropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetFogCutoffDistance`](look.md#exponentialheightfogcomponent) | `ExponentialHeightFogComponent` | From how far away it begins, and from where on there is none, as for the sky. |
| [`SetFogDensity`](look.md#exponentialheightfogcomponent) | `ExponentialHeightFogComponent` | How thick it is. |
| [`SetFogHeightFalloff`](look.md#exponentialheightfogcomponent) | `ExponentialHeightFogComponent` | How fast it gets thinner upwards. |
| [`SetFogInscatteringColor`](look.md#exponentialheightfogcomponent) | `ExponentialHeightFogComponent` | Its colour. |
| [`SetFogMaxOpacity`](look.md#exponentialheightfogcomponent) | `ExponentialHeightFogComponent` | How much it may hide: 1 is all. |
| [`SetFont`](menus.md#atrichtext) | `AtRichText` | Its font and size. |
| [`SetFont`](menus.md#textblock) | `TextBlock` | Its font and size. Take the old one with `unreal.object.get(text, "Font")`, change `Size` and give it back. |
| [`SetForceCreateAtomComponent`](sound.md#atomstatics) | `AtomStatics` | The game switches it on at the start of a battle and off at its end. By its name, a player is then made for each sound. |
| [`SetForcedLOD`](meshes.md#skinnedmeshcomponent) | `SkinnedMeshComponent` | Always one level of detail: 1 is the finest, 0 leaves it to the distance. |
| [`SetForwardAxis`](splines.md#splinemeshcomponent) | `SplineMeshComponent` | Which side of the mesh goes along the line. |
| [`SetGamePaused`](world.md#time) | `GameplayStatics` | Stops the game, or lets it go on. Whether it worked. The game itself pauses only for films and some scenes. What you pause you have to free again. |
| [`SetGenerateOverlapEvents`](collision.md#what-it-touches) | `PrimitiveComponent` | Whether anybody is told when something begins to touch it. |
| [`SetGlobalTimeDilation`](world.md#time) | `GameplayStatics` | How fast everything goes: 0.5 is half as fast. In a battle the game sets it for the short stop when a blow hits, and sets it back. |
| [`SetGrayOutColor`](menus.md#atrichtext) | `AtRichText` | Shows it grey, as something that cannot be chosen. |
| [`SetHiddenInGame`](actors.md#seen-or-not-1) | `SceneComponent` | Hides it too, by a switch of its own. Something is seen only when neither hides it. |
| [`SetIgnoreLookInput`](actors.md#controller) | `Controller` | Whether walking or looking around is switched off. Each `true` needs its own `false`: Unreal counts them. |
| [`SetIgnoreMoveInput`](actors.md#controller) | `Controller` | Whether walking or looking around is switched off. Each `true` needs its own `false`: Unreal counts them. |
| [`SetInnerConeAngle`](look.md#spotlightcomponent) | `SpotLightComponent` | Up to which angle it shines fully, and where it ends, in degrees from its middle. |
| [`SetInputMode_GameAndUIEx`](menus.md#widgetblueprintlibrary) | `WidgetBlueprintLibrary` | Whether keys go to the menus and the game, or only to the menus. The game does its own menus without this, so it is easy to lock the player out. |
| [`SetInputMode_UIOnlyEx`](menus.md#widgetblueprintlibrary) | `WidgetBlueprintLibrary` | Whether keys go to the menus and the game, or only to the menus. The game does its own menus without this, so it is easy to lock the player out. |
| [`SetInsertImageColor_All`](menus.md#atrichtext) | `AtRichText` | The colour of the icons: of all, or of those with this word in their tag. |
| [`SetInsertImageColor_ContainsTag`](menus.md#atrichtext) | `AtRichText` | The colour of the icons: of all, or of those with this word in their tag. |
| [`SetInsertImageOffset_All`](menus.md#atrichtext) | `AtRichText` | Moves the icons. |
| [`SetInstancePartPlayFrame`](menus.md#ssplayerwidget) | `SsPlayerWidget` | By name and use, the frame of an animation inside it that one of its parts shows. |
| [`SetIntensity`](look.md#lightcomponent) | `LightComponent` | How bright it is. A lamp needs thousands, the sun a few. |
| [`SetIntensity`](look.md#skylightcomponent) | `SkyLightComponent` | How bright it is, and its colour. |
| [`SetInterfacePropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetIntPropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetIsChecked`](menus.md#checkbox) | `CheckBox` | Whether it has the tick. |
| [`SetJustification`](menus.md#textlayoutwidget) | `TextLayoutWidget` | `"Left"`, `"Center"` or `"Right"`. |
| [`SetKeyboardFocus`](menus.md#mouse-and-keyboard) | `Widget` | Gives it the keys. |
| [`SetLightColor`](look.md#lightcomponent) | `LightComponent` | Its colour. `bSRGB` true for a colour as the screen shows it. |
| [`SetLightColor`](look.md#skylightcomponent) | `SkyLightComponent` | How bright it is, and its colour. |
| [`SetLightFalloffExponent`](look.md#pointlightcomponent) | `PointLightComponent` | How fast its light gets weaker with the distance, when it does not follow nature (`bUseInverseSquaredFalloff` false). |
| [`SetLightFunctionMaterial`](look.md#lightcomponent) | `LightComponent` | A material that gives its light a pattern, and the size of the pattern. |
| [`SetLightFunctionScale`](look.md#lightcomponent) | `LightComponent` | A material that gives its light a pattern, and the size of the pattern. |
| [`SetLightingChannels`](look.md#primitivecomponent) | `PrimitiveComponent` | Which of three groups of lights shine on it. |
| [`SetLinearColorCurve`](scenes.md#timelinecomponent) | `TimelineComponent` | Another curve for one of its tracks, by the track's name. |
| [`SetLocationAtSplinePoint`](splines.md#changing-it) | `SplineComponent` | Moves or turns a point. |
| [`SetLODDistanceScale`](meshes.md#staticmeshcomponent) | `StaticMeshComponent` | How soon it takes a coarser level of detail. |
| [`SetMapPropertyByName`](lists.md#blueprintmaplibrary) | `BlueprintMapLibrary` | Sets a map of an object: [`unreal.object`](../../REFERENCE.md#unrealobject). |
| [`SetMasterPoseComponent`](meshes.md#skinnedmeshcomponent) | `SkinnedMeshComponent` | Follows the bones of another mesh: clothes and hair as meshes of their own move with the body that way. |
| [`SetMaterial`](look.md#primitivecomponent) | `PrimitiveComponent` | The material of one part of the mesh, counted from 0. |
| [`SetMobility`](actors.md#moving-it-1) | `SceneComponent` | Whether it may move: `"Movable"`, or `"Static"`. A light or mesh from the editor often is `"Static"` and does not move or change before. |
| [`SetMobility`](actors.md#staticmeshactor) | `StaticMeshActor` | Whether it may move: `"Movable"` or `"Static"`. |
| [`SetNamePropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetNewTime`](scenes.md#timelinecomponent) | `TimelineComponent` | Goes to a second of it, without calling anybody. |
| [`SetObjectPropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetOcclusionMaskDarkness`](look.md#directionallightcomponent) | `DirectionalLightComponent` | How dark its rays are where something stands before it: 0 is black, 1 is no difference. |
| [`SetOffset_TextAndBrushIcon_All`](menus.md#atrichtext) | `AtRichText` | Moves the text and its icons. |
| [`SetOffsets`](menus.md#canvaspanelslot) | `CanvasPanelSlot` | Place and size in one, as `Left`, `Top`, `Right`, `Bottom`. When it is not stretched, `Right` and `Bottom` are its width and height. |
| [`SetOpacity`](menus.md#atrichtext) | `AtRichText` | Its colour, and how solid it is. |
| [`SetOpacity`](menus.md#image) | `Image` | The colour it is painted over with, and how solid it is. |
| [`SetOpacity`](menus.md#textblock) | `TextBlock` | How solid it is. |
| [`SetOuterConeAngle`](look.md#spotlightcomponent) | `SpotLightComponent` | Up to which angle it shines fully, and where it ends, in degrees from its middle. |
| [`SetOwner`](actors.md#holding-on-to-each-other) | `Actor` | The actor it belongs to. That says nothing about its place. |
| [`SetPadding`](menus.md#overlayslot) | `OverlaySlot` | How much room stays free around it. |
| [`SetPitchMultiplier`](sound.md#atomcomponent) | `AtomComponent` | How high it is: 1 is normal. |
| [`SetPlaybackPosition`](scenes.md#timelinecomponent) | `TimelineComponent` | The same; the last two inputs say whether marks on the way and the new values are told. |
| [`SetPlaybackPosition`](scenes.md#moviescenesequenceplayer) | `MovieSceneSequencePlayer` | Goes to a place in it, and does what lies on the way. |
| [`SetPlayFrame`](menus.md#ssplayerwidget) | `SsPlayerWidget` | Which frame it shows. The game sets bars and gauges this way: one frame for each value. |
| [`SetPlayRate`](meshes.md#playing-one-animation) | `SkeletalMeshComponent` | How fast: 1 is normal, below 0 backwards. |
| [`SetPlayRate`](scenes.md#timelinecomponent) | `TimelineComponent` | How fast: 1 is normal. |
| [`SetPlayRate`](scenes.md#moviescenesequenceplayer) | `MovieSceneSequencePlayer` | How fast: 1 is normal, below 0 backwards. |
| [`SetPosition`](meshes.md#playing-one-animation) | `SkeletalMeshComponent` | Goes to a second of it. `bFireNotifies` does what is marked in it on the way, such as sounds. |
| [`SetPosition`](menus.md#canvaspanelslot) | `CanvasPanelSlot` | Its place, counted from its anchor. |
| [`SetPositionInViewport`](menus.md#on-the-screen) | `UserWidget` | Where it is, and which point of it is there: `{ X = 0.5, Y = 0.5 }` is its middle. |
| [`SetPostProcessBlendWeight`](camera.md#cameracomponent) | `CameraComponent` | How strongly its own effects count: 0 to 1. |
| [`SetRelativeScale3D`](actors.md#moving-it-1) | `SceneComponent` | The same, as seen from what it hangs on. |
| [`SetRenderingPhase`](menus.md#retainerbox) | `RetainerBox` | Paints it only in each `TotalPhases`-th frame. |
| [`SetRenderOpacity`](menus.md#seen-or-not) | `Widget` | How solid it is, with all that is in it: 0 to 1. It keeps its room. |
| [`SetRenderScale`](menus.md#moved-without-a-new-layout) | `Widget` | Its size: 1 is normal. |
| [`SetRenderTransform`](menus.md#moved-without-a-new-layout) | `Widget` | All of that at once. |
| [`SetRenderTransformAngle`](menus.md#moved-without-a-new-layout) | `Widget` | Turns it, in degrees. |
| [`SetRenderTranslation`](menus.md#moved-without-a-new-layout) | `Widget` | Moves it, in points of the menu. |
| [`SetRotationAtSplinePoint`](splines.md#changing-it) | `SplineComponent` | Moves or turns a point. |
| [`SetRotatorPropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetScalarParameterValue`](look.md#kismetmateriallibrary) | `KismetMaterialLibrary` | A number or colour many materials share, in a *parameter collection*, such as the wind. |
| [`SetScalarParameterValue`](look.md#materialinstancedynamic) | `MaterialInstanceDynamic` | A number, a colour or a picture of it, by the material's own name for it. A name it does not have does nothing. |
| [`SetScaleAtSplinePoint`](splines.md#changing-it) | `SplineComponent` | Moves or turns a point. |
| [`SetScrollOffset`](menus.md#scrollbox) | `ScrollBox` | How far it is scrolled, and how far it can be. |
| [`SetSequence`](scenes.md#levelsequenceactor) | `LevelSequenceActor` | Which sequence it plays. |
| [`SetShadowColorAndOpacity`](menus.md#atrichtext) | `AtRichText` | Where its shadow is, and its colour. |
| [`SetShadowOffset`](menus.md#atrichtext) | `AtRichText` | Where its shadow is, and its colour. |
| [`SetShadowOffset`](menus.md#textblock) | `TextBlock` | How far its shadow lies from it. |
| [`SetShouldBeLoaded`](world.md#levelstreaming) | `LevelStreaming` | Shows or hides it; loads or removes it. It takes some frames. |
| [`SetShouldBeVisible`](world.md#levelstreaming) | `LevelStreaming` | Shows or hides it; loads or removes it. It takes some frames. |
| [`SetSimulatePhysics`](collision.md#falling-and-being-pushed) | `PrimitiveComponent` | Whether it falls and is pushed. It lets go of what it hangs on. |
| [`SetSize`](menus.md#canvaspanelslot) | `CanvasPanelSlot` | Its size. |
| [`SetSize`](menus.md#spacer) | `Spacer` | How large it is. |
| [`SetSkeletalMesh`](meshes.md#skinnedmeshcomponent) | `SkinnedMeshComponent` | Another mesh. It has to fit the same skeleton, or the figure loses its animation. The materials of the old one stay on it where they were set by hand. |
| [`SetSound`](sound.md#atomcomponent) | `AtomComponent` | Another sound. |
| [`SetSphereRadius`](collision.md#spherecomponent) | `SphereComponent` | Its radius, before its own scale. |
| [`SetSplinePointType`](splines.md#changing-it) | `SplineComponent` | How the line goes from there. |
| [`SetSplineUpDir`](splines.md#splinemeshcomponent) | `SplineMeshComponent` | Where its top points. |
| [`SetStartAndEnd`](splines.md#splinemeshcomponent) | `SplineMeshComponent` | From where to where it goes, and in which direction it starts and ends. |
| [`SetStartDistance`](look.md#exponentialheightfogcomponent) | `ExponentialHeightFogComponent` | From how far away it begins, and from where on there is none, as for the sky. |
| [`SetStartRoll`](splines.md#splinemeshcomponent) | `SplineMeshComponent` | How far it is turned around the line at both ends, in radians. |
| [`SetStaticMesh`](meshes.md#staticmeshcomponent) | `StaticMeshComponent` | Another mesh. It stays as it was when it is not movable. |
| [`SetStringPropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetStructurePropertyByName`](system.md#values) | `KismetSystemLibrary` | The same for a value with several parts. Not for a script: it takes a value of any type. |
| [`SetTangentAtSplinePoint`](splines.md#changing-it) | `SplineComponent` | How the line goes through a point; the second gives coming and leaving apart. |
| [`SetTangentsAtSplinePoint`](splines.md#changing-it) | `SplineComponent` | How the line goes through a point; the second gives coming and leaving apart. |
| [`SetTemplate`](look.md#particlesystemcomponent) | `ParticleSystemComponent` | Another effect. |
| [`SetText`](menus.md#atrichtext) | `AtRichText` | What it says, with its tags. |
| [`SetText`](menus.md#editabletextbox) | `EditableTextBox` | What is in it. |
| [`SetText`](menus.md#textblock) | `TextBlock` | What it says. |
| [`SetTextPropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetTextRenderColor`](look.md#textrendercomponent) | `TextRenderComponent` | Its colour. |
| [`SetTexture`](sound.md#manacomponent) | `ManaComponent` | The picture the film is painted into. |
| [`SetTextureParameterValue`](look.md#materialinstancedynamic) | `MaterialInstanceDynamic` | A number, a colour or a picture of it, by the material's own name for it. A name it does not have does nothing. |
| [`SetTickableWhenPaused`](actors.md#its-own-time) | `Actor` | Whether it goes on while the game is paused. |
| [`SetTickableWhenPaused`](actors.md#actorcomponent) | `ActorComponent` | Whether it goes on while the game is paused. |
| [`SetTimelineLength`](scenes.md#timelinecomponent) | `TimelineComponent` | How long it is, in seconds. |
| [`SetTransformPropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetTranslucentSortPriority`](look.md#primitivecomponent) | `PrimitiveComponent` | Which of two see-through things is painted over the other: the higher number. |
| [`SetUpVectorAtSplinePoint`](splines.md#changing-it) | `SplineComponent` | Moves or turns a point. |
| [`SetValue`](menus.md#slider) | `Slider` | Where it is, 0 to 1 if its makers left it so. |
| [`SetVectorCurve`](scenes.md#timelinecomponent) | `TimelineComponent` | Another curve for one of its tracks, by the track's name. |
| [`SetVectorParameter`](look.md#fxsystemcomponent) | `FXSystemComponent` | A number, a place, a colour or an actor the effect asks for by name. |
| [`SetVectorParameterValue`](look.md#kismetmateriallibrary) | `KismetMaterialLibrary` | A number or colour many materials share, in a *parameter collection*, such as the wind. |
| [`SetVectorParameterValue`](look.md#materialinstancedynamic) | `MaterialInstanceDynamic` | A number, a colour or a picture of it, by the material's own name for it. A name it does not have does nothing. |
| [`SetVectorPropertyByName`](system.md#values) | `KismetSystemLibrary` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. |
| [`SetViewTargetWithBlend`](camera.md#playercontroller) | `PlayerController` | Lets the picture look through another actor's camera, going there in `BlendTime` seconds. Give the player's figure to come back. `BlendFunc` is `"VTBlend_Linear"` or another curve. |
| [`SetVisibility`](actors.md#seen-or-not-1) | `SceneComponent` | Shows or hides it. `bPropagateToChildren` true does the same with all that hangs on it. |
| [`SetVisibility`](menus.md#seen-or-not) | `Widget` | `"Visible"` shown; `"HitTestInvisible"` and `"SelfHitTestInvisible"` shown, but the mouse goes through; `"Hidden"` gone, its room stays empty; `"Collapsed"` gone with its room. Hide things with `"Collapsed"` and show them with `"SelfHitTestInvisible"`, as the game does. |
| [`SetVolume`](sound.md#atomcomponent) | `AtomComponent` | How loud it is: 1 is normal. |
| [`SetVolume`](sound.md#manacomponent) | `ManaComponent` | How loud it is. |
| [`SetVolumetricScatteringIntensity`](look.md#lightcomponent) | `LightComponent` | How much it lights up fog. |
| [`SetWorldScale3D`](actors.md#moving-it-1) | `SceneComponent` | Its place, turn or size on the map. |
| [`SetZOrder`](menus.md#canvaspanelslot) | `CanvasPanelSlot` | Which is in front: the higher number. |
| [`ShowMaterialSection`](meshes.md#skinnedmeshcomponent) | `SkinnedMeshComponent` | Shows or hides the parts of the mesh that have this material. |
| [`Sin`](math.md#angles) | `KismetMathLibrary` | With radians, as Lua's `math.sin` and the others. |
| [`SlotAsCanvasSlot`](menus.md#widgetlayoutlibrary) | `WidgetLayoutLibrary` | How a widget lies in its panel: the slot, for the functions of `CanvasPanelSlot` or `OverlaySlot`. No object when it lies in another kind of panel. |
| [`SlotAsOverlaySlot`](menus.md#widgetlayoutlibrary) | `WidgetLayoutLibrary` | How a widget lies in its panel: the slot, for the functions of `CanvasPanelSlot` or `OverlaySlot`. No object when it lies in another kind of panel. |
| [`SpawnDecalAtLocation`](world.md#making-things) | `GameplayStatics` | Paints a picture onto the ground or a wall. `DecalSize` is half the size of the box it paints in, `LifeSpan` how many seconds it stays; 0 is for ever. |
| [`SpawnDecalAttached`](world.md#making-things) | `GameplayStatics` | Paints a picture onto the ground or a wall. `DecalSize` is half the size of the box it paints in, `LifeSpan` how many seconds it stays; 0 is for ever. |
| [`SpawnEmitterAtLocation`](world.md#making-things) | `GameplayStatics` | Shows a particle effect at a place. With `bAutoDestroy` it goes when it is over. `PoolingMethod` is `"None"`. |
| [`SpawnEmitterAttached`](world.md#making-things) | `GameplayStatics` | The same on something that moves, at a bone or socket of it. `LocationType` is `"KeepRelativeOffset"`: the place counts from there. |
| [`SpawnObject`](world.md#making-things) | `GameplayStatics` | Makes an object that is no thing on the map, such as a manager. `Outer` is what it belongs to. When nothing in the game holds it, Unreal removes it after a while. |
| [`SpawnSound2D`](sound.md#atomstatics) | `AtomStatics` | Plays a sound for the player, wherever they stand, and gives its player. The game's own menus use it with `1, 0, false, true`. `PitchMultiplier` 2 is twice as high. |
| [`SpawnSoundAtLocation`](sound.md#atomstatics) | `AtomStatics` | Plays it at a place of the map and gives its player. |
| [`SpawnSoundAttached`](sound.md#atomstatics) | `AtomStatics` | Plays it on something that moves, such as a hand of a figure. |
| [`SphereTraceMulti`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with a ball of `Radius` that moves from start to end. Start and end may be nearly the same place: then it tells what is near. |
| [`SphereTraceMultiForObjects`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with a ball of `Radius` that moves from start to end. Start and end may be nearly the same place: then it tells what is near. |
| [`SphereTraceSingle`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with a ball of `Radius` that moves from start to end. Start and end may be nearly the same place: then it tells what is near. |
| [`SphereTraceSingleForObjects`](collision.md#kismetsystemlibrary) | `KismetSystemLibrary` | The same with a ball of `Radius` that moves from start to end. Start and end may be nearly the same place: then it tells what is near. |
| [`Split`](text.md#blueprintpathslibrary) | `BlueprintPathsLibrary` | Folder, name and ending of a path. |
| [`Split`](text.md#parts-of-a-text) | `KismetStringLibrary` | Whether `InStr` is in the text, what stands before it and what behind it. `SearchCase` is `"IgnoreCase"` or `"CaseSensitive"`, `SearchDir` `"FromStart"` or `"FromEnd"`. |
| [`Sqrt`](math.md#rounding-and-limits) | `KismetMathLibrary` | `a * a`, `math.sqrt(a)` and `a ^ b`. |
| [`Square`](math.md#rounding-and-limits) | `KismetMathLibrary` | `a * a`, `math.sqrt(a)` and `a ^ b`. |
| [`StartCameraShake`](camera.md#playercameramanager) | `PlayerCameraManager` | Shakes it, by a class of shakes. `Scale` is how strongly; `PlaySpace` is `"CameraLocal"`. Gives the shake, for stopping it. |
| [`StartMatineeCameraShake`](camera.md#matineecamerashake) | `MatineeCameraShake` | Shakes the camera of a manager by one of these classes. |
| [`StartsWith`](text.md#looking-into-a-text) | `KismetStringLibrary` | Whether it begins or ends with another. |
| [`Stop`](sound.md#atomcomponent) | `AtomComponent` | Ends it. |
| [`Stop`](sound.md#manacomponent) | `ManaComponent` | Starts and ends it. |
| [`Stop`](meshes.md#playing-one-animation) | `SkeletalMeshComponent` | The same in steps: which one, begin, stop. |
| [`Stop`](scenes.md#timelinecomponent) | `TimelineComponent` | Stops it where it is. |
| [`Stop`](scenes.md#moviescenesequenceplayer) | `MovieSceneSequencePlayer` | Ends it and goes to its end. |
| [`StopAllAnimations`](menus.md#its-own-movements) | `UserWidget` | Ends one, or all. |
| [`StopAllCameraShakes`](camera.md#playercameramanager) | `PlayerCameraManager` | Ends one, or all. `bImmediately` false lets it fade. |
| [`StopAnimation`](menus.md#its-own-movements) | `UserWidget` | Ends one, or all. |
| [`StopCameraShake`](camera.md#playercameramanager) | `PlayerCameraManager` | Ends one, or all. `bImmediately` false lets it fade. |
| [`StopMovementImmediately`](actors.md#movementcomponent) | `MovementComponent` | Stops it at once. |
| [`Subtract_ByteByte`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0. |
| [`Subtract_FloatFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0. |
| [`Subtract_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | `a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0. |
| [`Subtract_Vector2DVector2D`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | The same with two numbers. |
| [`Subtract_VectorFloat`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`. |
| [`Subtract_VectorVector`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`. |
| [`TEase`](math.md#movement-that-eases) | `KismetMathLibrary` | Like `Lerp`, but not evenly: `EasingFunc` gives the curve, such as `"SinusoidalInOut"`, `"EaseOut"` or `"ExpoIn"`. *In* starts slowly, *Out* ends slowly. `BlendExp` is how strong `"EaseIn"`, `"EaseOut"` and `"EaseInOut"` are (2 is usual); `Steps` counts only for `"Step"`. |
| [`TextIsEmpty`](text.md#kismettextlibrary) | `KismetTextLibrary` | `text == ""`. |
| [`Tick`](menus.md#on-the-screen) | `UserWidget` | One frame. What the engine calls; a mod only watches it. |
| [`TLerp`](math.md#movement-that-eases) | `KismetMathLibrary` | The same for place, turn and size together. `InterpMode` says how the turn goes: `"QuatInterp"` the shortest way, `"EulerInterp"` angle by angle. |
| [`ToIndex`](sound.md#manacomponent) | `ManaComponent` | Goes to the film with this number in its list. |
| [`TransactObject`](system.md#nothing-happens) | `KismetSystemLibrary` | The editor's undo. The finished game does nothing. |
| [`TransformDirection`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | A place, a direction or a turn given from something's point of view, in the world. A direction does not change its length. |
| [`TransformLocation`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | A place, a direction or a turn given from something's point of view, in the world. A direction does not change its length. |
| [`TransformRotation`](math.md#place-turn-and-size-together) | `KismetMathLibrary` | A place, a direction or a turn given from something's point of view, in the world. A direction does not change its length. |
| [`TryGetPawnOwner`](meshes.md#animinstance) | `AnimInstance` | The figure it moves. |
| [`Unhandled`](menus.md#widgetblueprintlibrary) | `WidgetBlueprintLibrary` | The answers a widget gives to a key: it was for me, or let the next one have it. |
| [`UnHideBoneByName`](meshes.md#skinnedmeshcomponent) | `SkinnedMeshComponent` | Makes a bone and all that hangs on it vanish, and brings it back. `PhysBodyOption` is `"PBO_None"`. |
| [`UnloadPrimaryAsset`](system.md#loading) | `KismetSystemLibrary` | Lets go of assets the game loaded by name in groups. |
| [`UnloadPrimaryAssetList`](system.md#loading) | `KismetSystemLibrary` | Lets go of assets the game loaded by name in groups. |
| [`UnloadStreamLevel`](world.md#maps) | `GameplayStatics` | Removes a part of a map. |
| [`UnloadStreamLevelBySoftObjectPtr`](world.md#maps) | `GameplayStatics` | Removes a part of a map. |
| [`UpdateMesh`](splines.md#splinemeshcomponent) | `SplineMeshComponent` | Works it out anew after changes with `bUpdateMesh` false. |
| [`UpdatePlayer`](menus.md#ssplayerwidget) | `SsPlayerWidget` | Moves it on by so many seconds. For one that does not do that by itself. |
| [`UpdateSpline`](splines.md#changing-it) | `SplineComponent` | Works the line out anew. |
| [`UserConstructionScript`](actors.md#what-the-engine-calls) | `Actor` | It is put together, before it begins to live. |
| [`VEase`](math.md#movement-that-eases) | `KismetMathLibrary` | Like `Lerp`, but not evenly: `EasingFunc` gives the curve, such as `"SinusoidalInOut"`, `"EaseOut"` or `"ExpoIn"`. *In* starts slowly, *Out* ends slowly. `BlendExp` is how strong `"EaseIn"`, `"EaseOut"` and `"EaseInOut"` are (2 is usual); `Steps` counts only for `"Step"`. |
| [`Vector2DInterpTo`](math.md#movement-that-eases) | `KismetMathLibrary` | Goes from `Current` towards `target`: fast while far away, slower as it comes near. `InterpSpeed` 5 is nearly there after a second, 10 after half of one. 0 jumps to the target. |
| [`Vector2DInterpTo_Constant`](math.md#movement-that-eases) | `KismetMathLibrary` | The same at an even pace: `InterpSpeed` is how much it moves in a second, in units or degrees. |
| [`Vector_Distance`](math.md#places-and-directions) | `KismetMathLibrary` | How far two places are from each other, in centimetres. |
| [`Vector_DistanceSquared`](math.md#places-and-directions) | `KismetMathLibrary` | The square of it. Enough to compare two distances. |
| [`Vector_Down`](math.md#places-and-directions) | `KismetMathLibrary` | `{ Z = 1 }`, `{ Z = -1 }` and `{ X = 1, Y = 1, Z = 1 }`. |
| [`Vector_GetAbs`](math.md#places-and-directions) | `KismetMathLibrary` | The vector without minus signs. |
| [`Vector_IsNearlyZero`](math.md#places-and-directions) | `KismetMathLibrary` | Whether all three numbers are nearly 0. |
| [`Vector_Normal2D`](math.md#places-and-directions) | `KismetMathLibrary` | The direction on the ground, with length 1 and `Z` 0. |
| [`Vector_NormalUnsafe`](math.md#places-and-directions) | `KismetMathLibrary` | `Normal` without its check: a vector of length 0 gives no usable number. |
| [`Vector_One`](math.md#places-and-directions) | `KismetMathLibrary` | `{ Z = 1 }`, `{ Z = -1 }` and `{ X = 1, Y = 1, Z = 1 }`. |
| [`Vector_Up`](math.md#places-and-directions) | `KismetMathLibrary` | `{ Z = 1 }`, `{ Z = -1 }` and `{ X = 1, Y = 1, Z = 1 }`. |
| [`VInterpTo`](math.md#movement-that-eases) | `KismetMathLibrary` | Goes from `Current` towards `target`: fast while far away, slower as it comes near. `InterpSpeed` 5 is nearly there after a second, 10 after half of one. 0 jumps to the target. |
| [`VInterpTo_Constant`](math.md#movement-that-eases) | `KismetMathLibrary` | The same at an even pace: `InterpSpeed` is how much it moves in a second, in units or degrees. |
| [`VLerp`](math.md#movement-that-eases) | `KismetMathLibrary` | The mix of `A` and `B`: `Alpha` 0 is all `A`, 0.5 the middle, 1 all `B`. |
| [`VSize`](math.md#places-and-directions) | `KismetMathLibrary` | How long a vector is. |
| [`VSize2D`](math.md#places-and-directions) | `KismetMathLibrary` | How long a vector is. |
| [`VSizeSquared`](math.md#places-and-directions) | `KismetMathLibrary` | The square of its length. |
| [`VSizeXY`](math.md#places-and-directions) | `KismetMathLibrary` | How long it is on the ground, without its height. |
| [`WasInputKeyJustPressed`](input.md#playercontroller) | `PlayerController` | Whether a key went down, or up, in this frame. |
| [`WasInputKeyJustReleased`](input.md#playercontroller) | `PlayerController` | Whether a key went down, or up, in this frame. |
| [`WasRecentlyRendered`](actors.md#seen-or-not) | `Actor` | Whether it was on the screen within the last `Tolerance` seconds. |
| [`WasRecentlyRendered`](look.md#primitivecomponent) | `PrimitiveComponent` | Whether it was on the screen within the last `Tolerance` seconds. |
| [`Xor_IntInt`](math.md#what-a-script-writes-itself) | `KismetMathLibrary` | The bits of whole numbers: `a & b`, `a \| b`, `a ~ b`, `~a`. |
