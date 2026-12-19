# Waves — contexto del proyecto

Roguelike de oleadas en **Unreal Engine 5.9** (migrado desde 5.6). Personaje jugable: **Aurora** de Paragon (`Content/ParagonAurora`). Enemigos: Dragón (`FourEvilDragonsPBR`) y Mutante (`Mutant`). Todo el combate usa **GAS** (Gameplay Ability System). El usuario habla español.

## Compilar

- Motor: `E:\UE_5.9`. Compila con MSVC **14.52** (VS 2026). UE 5.9 bloquea la 14.51.
- Comando (cierra el editor antes, o usa Live Coding desde el editor):
  `E:\UE_5.9\Engine\Build\BatchFiles\Build.bat WavesEditor Win64 Development -Project="E:\UE Project\Waves 5.9\Waves.uproject" -WaitMutex -NoHotReload`
- Último resultado: **compila sin errores ni avisos** en 5.9 (2026-12-18).

## Conexión MCP con el editor

- Plugins `ModelContextProtocol` y `AllToolsets` activados en `Waves.uproject`.
- Arranque automático en `Config/DefaultEditorPerProjectUserSettings.ini` (sección `[/Script/ModelContextProtocol.ModelContextProtocolSettings]`; en 5.9 ya no es `ModelContextProtocolEngine`).
- `.mcp.json` en la raíz → `http://127.0.0.1:8000/mcp` (servidor `unreal-mcp`).
- Ver "Chuleta MCP" abajo antes de llamar herramientas.
- Los 9 Blueprints de habilidades/enemigos compilan limpios en 5.9.

## Código C++ (`Source/Waves`)

- `BaseCharacter` (ASC + atributos, habilidades de inicio, `OnHealthChanged` → `HandleDeath`), `WAV_PlayerCharacter` (ASC vive en `WAV_PlayerState`), `WAV_Enemy` (ASC propio).
- `WAV_PlayerController`: Enhanced Input → activa habilidades por tag (`WavesTags.WavesAbilities.BasicAttack / SpecialAttack / Definitive / Dodge`), definidos en `Utils/GameplayTags`.
- `WAV_SearchForTarget`: IA enemiga en GAS (busca al jugador por tag `Player`, se acerca con `AITask_MoveTo`, ataca con `WavesTags.WavesAbilities.Enemy.Attack`).
- `WAV_Projectile`: actor base con `ProjectileMovementComponent` (sin colisión ni daño en C++).
- Atributos: `WAV_BaseAttributeSet` (Health, MaxHealth), `WAV_PlayerAttributeSet` (+ CurrentExperience, ExperienceForNextLevel, Money).
- Frontend UI con **CommonUI**: `FrontendUISubsystem`, `Widget_PrimaryLayout` (stacks por tag `Frontend.WidgetStack.*`), `WAV_AsyncAction_PushSoftWidget`, `FrontendDeveloperSettings` (mapa `Frontend.Widget.*` → widget). Mapa inicial: `MainMenuMap` con pantalla "Press Any Key".

## Habilidades del jugador (Blueprints en `Content/Waves/AbilitySystem/Abilities/Player`)

| Habilidad | Implementación | Estado |
|---|---|---|
| `GA_BasicAttack` (combo) | `FlipFlop` que alterna `Primary_Attack_B_Montage` / `Primary_Attack_C_Montage` | Funciona; solo 2 golpes alternados, sin ventana de combo real, **sin daño** |
| `GA_SpecialAttack` (proyectil de hielo) | `Primary_Attack_A_Montage` → notify `AN_SpawnIceChunk` → spawnea `BP_WAV_IceChunk` (hijo de `AWAV_Projectile`, malla `SM_Ice_Chunk`) en un socket | Hecho (daño desde la fase 1), cooldown 3 s |
| `GA_Dodge` | `AM_Dodge` + `ApplyRootMotionConstantForce` en la última dirección de input | Hecho, cooldown 1 s |
| `GA_Definitive` (explosión de hielo) | `UWAV_AreaBurstAbility` + `AM_Aurora_Definitive` (fase 4) | Hecho, cooldown 20 s |

## Plan v1 (rama `feature/v1`) — una sesión por fase

Decisiones del usuario: oleadas **infinitas** que escalan; XP → subir de nivel eligiendo **1 de 3 mejoras** (dinero fuera de v1); definitiva = **explosión de hielo** en área (daño + ralentizar); al morir **Game Over** (oleada alcanzada, Reintentar / Menú).
Reparto: sistemas en C++, contenido en Blueprints (editados por MCP). Probar en PIE solo al final de cada fase, luego commit (código + `Content/Waves`) y marcar la fase aquí.

- [x] **0. Preparar** — fin de `GA_SpecialAttack`; giro de enemigos en C++ (`AWAV_Enemy::RotateToTarget_Implementation`, `RotateToTargetDuration`); `GetAttributeSet()` en enemigo y jugador; Content/Waves en LFS.
- [x] **1. Daño y muerte** (probado en PIE 2026-12-18)
  - Atributos `AttackPower` (multiplicador, 1 por defecto) e `IncomingDamage` (meta → resta Health, mín. 0, evento `WavesTags.Events.Death`).
  - Daño: `UWAV_DamageEffect` (GE C++ instantáneo, SetByCaller `WavesTags.Data.Damage`) aplicado con `UWAV_BlueprintLibrary::ApplyDamage(Source, Target, BaseDamage)` (× `AttackPower`, solo entre bandos hostiles por tags `Player`/`Enemy`, envía `HitReact` al objetivo vivo). También `AreHostile`, `GetAttackPower`.
  - Melee: `UANS_MeleeTrace` (sweep por sockets, evento `WavesTags.Events.MeleeHit` una vez por actor) + `UWAV_DamageAbility` (padre de `GA_BasicAttack` 20, `GA_DragonAttack` 25, `GA_MutantAttack` 10; escucha el evento y aplica `BaseDamage`). Montajes con el notify copiados a `Content/Waves/Animations/` (los originales de Paragon/Mutant/Dragon están en `.gitignore`).
  - `AWAV_Projectile`: esfera de colisión raíz, `BaseDamage` ExposeOnSpawn, fuente = Instigator/Owner, se destruye al impactar (evento BP `OnImpact`), vida 5 s. `AN_SpawnIceChunk` pasa Owner = Aurora.
  - Muerte/hit react en `ABaseCharacter` (`DeathAnimation`, `HitReactAnimation`, `AnimSlotName`; Aurora usa slot `FullBody`), `OnDeath`, enemigo `DeathLifeSpan` 5 s. El controlador ignora habilidades si el pawn está muerto.
  - `GE_PlayerInitAttributes` arreglado: la causa era un `ClassRedirects` viejo en `DefaultEngine.ini` (WAV_PlayerAttributeSet → WAV_BaseAttributeSet), eliminado.
  - `AcceptanceRadius`: Mutante 50, Dragón 80 (antes atacaban sin alcanzar).
- [x] **2. Oleadas** (probado en PIE 2026-12-18: oleadas 1→2→3 con 2/3/4 enemigos, niveles 1/2/3)
  - `AWAV_GameMode` (`Source/Waves/*/Game/`, padre de `BP_WAV_GameMode`): `Intermission` (`FirstWaveDelay` 3 s / `TimeBetweenWaves` 5 s) → `InProgress` (spawn de 1 enemigo cada `SpawnInterval` 0,5 s) → oleada superada cuando mueren todos (`OnDeath`, o `OnDestroyed` si desaparecen sin morir). Delegados `OnWaveStarted(Wave, Count)`, `OnWaveCleared(Wave)`, `OnEnemiesRemainingChanged(Remaining)` (incluye los que faltan por aparecer); `StartWaves`/`StopWaves`, `GetCurrentWave`, `GetEnemiesRemaining`, `GetWavePhase`, `GetTimeUntilNextWave`. Si una oleada no consigue spawnear nada, se detiene con error en `LogWavesGameMode`.
  - Spawn diferido: `SetCharacterLevel(level)` + `AutoPossessAI = PlacedInWorldOrSpawned` antes de `FinishSpawning` (los BP de enemigos tienen `PlacedInWorld`). `ABaseCharacter::CharacterLevel` (EditAnywhere) → level de `InitAttributesEffect`.
  - `AWAV_EnemySpawnPoint`: punto en el suelo + `SpawnRadius` aleatorio, sube la cápsula del enemigo. Mapa `Main`: 4 en (±2400, ±2400), mirando al centro; se quitaron el Dragón y el Mutante colocados.
  - `UWAV_WaveDataAsset` → `Content/Waves/Data/Waves/DA_Waves`: Mutante (peso 1, desde oleada 1), Dragón (peso 0,25, desde oleada 3). Curvas `C_WaveEnemyCount` (1→2, 10→12, 100→60) y `C_WaveEnemyLevel` (nivel = oleada); sin curva: 2+oleada / oleada.
  - Escalado: `CT_EnemyScaling` (filas `HealthScale` 1+0,3·(L−1), `AttackPowerScale` 1+0,1·(L−1)); `GE_MutantIntitAttributes` y `GE_DragonInitAttributes` multiplican Health/MaxHealth por `HealthScale` y ahora también ponen `AttackPower` = `AttackPowerScale`.
  - Truco MCP: los `FScalableFloat` dentro de los modificadores de un GE no se pueden editar con `set_editor_property` ("cannot be edited on instances"); usar `modifier.export_text()` → editar el texto → `GameplayModifierInfo().import_text(...)` y reasignar `modifiers` en el CDO.
- [x] **3. Progresión** (probado en PIE 2026-12-18: 2 Mutantes = 20 XP; +100 XP → niveles 2 y 3 en cola, pausa, 3 opciones, cada elección aplica su GE y al final se reanuda)
  - XP: `AWAV_Enemy::ExperienceReward` (Mutante 10, Dragón 30) × (1 + `ExperienceRewardPerLevel` 0,25 · (CharacterLevel−1)). Al morir se da al asesino (`ABaseCharacter::GetLastDamageInstigator`, si tiene tag `Player`) o al pawn del jugador 0, con `UWAV_BlueprintLibrary::GrantExperience` → `UWAV_ExperienceEffect` (GE C++ instantáneo, SetByCaller `WavesTags.Data.Experience` sobre `CurrentExperience`).
  - Nivel: atributos `Level` (empieza en 1) y `CooldownReduction` (0..`MaxCooldownReduction` 0,6; lo usarán los cooldowns de la fase 4) en `UWAV_PlayerAttributeSet`. Al ganar XP, cada `ExperienceForNextLevel` completo sube un nivel, guarda el sobrante y multiplica el umbral por `ExperienceGrowthFactor` 1,3 (50 → 65 → 85 → 110…).
  - Atributo `MoveSpeedMultiplier` (set base, mín. 0,1): `ABaseCharacter::BindAttributeCallbacks` (antes `BindHealthChanged`) pone `MaxWalkSpeed` = velocidad base × multiplicador. Sirve también para el ralentizado de la fase 4. Subir `MaxHealth` después de la inicialización sube la vida actual lo mismo (`PostAttributeChange`).
  - `UWAV_ProgressionComponent` (en `AWAV_PlayerState`; `FindProgressionComponent(pawn/controller/PS)`): escucha `Level`, encola los niveles, y en el tick siguiente pausa con `SetGamePaused` (congela IA, timers, oleadas y proyectiles; CommonUI sigue recibiendo input) y ofrece `ChoicesPerLevel` mejoras distintas al azar. API para la UI de la fase 5: `OnLevelUp(NewLevel, Pending)`, `OnUpgradeChoicesReady(TArray<FWAV_UpgradeChoice>)`, `OnUpgradeChosen`, `OnUpgradeSelectionFinished`, `ChooseUpgrade(Index)`, `GetCurrentChoices`, `IsChoosingUpgrade`, `GetPendingLevelUps`, `GetPlayerLevel`. No reanuda una pausa que no hizo él.
  - `UWAV_UpgradeDataAsset` → `Content/Waves/Data/Upgrades/DA_Upgrades` (asignado al componente en `BP_WAV_PlayerState`): nombre, descripción, icono opcional, GE infinito, `MaxPicks`, `bEnabled`. GEs en `Content/Waves/AbilitySystem/Effects/Upgrades/`: `GE_Upgrade_Damage` (AttackPower +0,15), `GE_Upgrade_MaxHealth` (+20), `GE_Upgrade_MoveSpeed` (+0,1), `GE_Upgrade_Cooldown` (CooldownReduction +0,08, **desactivada** hasta la fase 4). Con solo 3 activas, siempre salen las 3.
  - UI provisional: el componente escribe las opciones en pantalla (`bPrintChoicesOnScreen`) y se elige por consola con `WavesChooseUpgrade <índice>`; `WavesGiveXP <cantidad>` para pruebas (ambos en `AWAV_PlayerController`).
  - Python: `unreal.AbilitySystemBlueprintLibrary` no existe; leer atributos con `unreal.find_object(player_state, 'AttributeSet').get_editor_property('level').get_editor_property('current_value')`. `is_alive` de los personajes es la propiedad bool, no una función.
- [x] **4. Definitiva y cooldowns** (probado en PIE 2026-12-18: definitiva −40 de vida y ralentiza al Mutante a 3 m, no al de 22 m; las tres habilidades no se repiten durante el cooldown y sí después; "Concentración" deja esquive 0,92 s y especial 2,76 s)
  - `UWAV_GameplayAbility` (`Source/Waves/*/AbilitySystem/Abilities/`): base de todas las habilidades (padre de `UWAV_DamageAbility`, `GA_SpecialAttack`, `GA_Dodge`). Hace `CommitAbility` sola al activarse (`bCommitOnActivate`; los grafos BP no necesitan nodo Commit). Cooldown: `CooldownDuration` (s) × (1 − `CooldownReduction` del dueño, máx. 0,95) con `CooldownEffectClass` = `UWAV_CooldownEffect` (GE C++ con duración SetByCaller `WavesTags.Data.Cooldown`) y `CooldownTags` añadidos como tags concedidos dinámicos. **No usar `CooldownGameplayEffectClass`**: el compilador de BP de 5.9 da error si ese GE no concede tags estáticos.
  - Valores: `GA_SpecialAttack` 3 s (`WavesTags.Cooldown.SpecialAttack`), `GA_Dodge` 1 s (`.Dodge`), `GA_Definitive` 20 s (`.Definitive`). La mejora `GE_Upgrade_Cooldown` ("Concentración", −8 %) ya está activa en `DA_Upgrades`.
  - HUD: `UWAV_BlueprintLibrary::GetAbilityCooldown(Actor, AbilityTag, TimeRemaining, CooldownDuration)` (por tag de habilidad, p. ej. `WavesTags.WavesAbilities.Dodge`) y `GetCooldownRemainingForTags`. En Python devuelven `None` cuando la habilidad está lista.
  - Definitiva: `UWAV_AreaBurstAbility` (padre de `GA_Definitive`, `BaseDamage` 40, `Radius` 600, `SlowEffect` = `GE_Slow`, `bDrawDebug`). Escucha `WavesTags.Events.AreaBurst`, que envía el notify C++ `UAN_SendGameplayEvent` a 0,45 s de `Content/Waves/Animations/Player/AM_Aurora_Definitive` (animación `Cast` de Paragon, slot `UpperBody`), y hace un overlap de esfera (Pawn) → `ApplyDamage` + `ApplySlow` a cada hostil vivo. Evento BP `OnBurst(Center, HitActors)` para FX.
  - Slow: `UWAV_SlowEffect` → `Content/Waves/AbilitySystem/Effects/GE_Slow`: 3 s, `MoveSpeedMultiplier` × 0,5 (MultiplyAdditive), 1 stack que refresca duración. `UWAV_BlueprintLibrary::ApplySlow(Source, Target, SlowEffect)` además concede `WavesTags.Status.Slowed`. Medido: Mutante 600 → 300 cm/s y vuelve a 600 al expirar.
  - `GA_Dodge` ahora termina la habilidad al acabar `AM_Dodge` (antes nunca llamaba a `EndAbility`).
  - PIE por MCP: dos Mutantes matan a Aurora (100 de vida) en ~15 s; para probar con calma, aplicar `GE_Upgrade_MaxHealth` muchas veces con `asc.apply_gameplay_effect_to_self(ge, 1.0, asc.make_effect_context())` justo tras `StartPIE`. Al subir de nivel el juego se pausa (tiempo congelado) hasta `choose_upgrade(i)` del `WAV_ProgressionComponent`. Bools de structs en Python sin la `b` (`enabled`).
- [x] **5. UI (CommonUI)** (probado en PIE 2026-12-18 desde `MainMenuMap`: Press Any Key → menú → JUGAR → HUD con vida/XP/nivel/oleada/enemigos y cooldown de la definitiva; +60 XP → pantalla "¡NIVEL 2!" con 3 cartas, juego pausado, clic aplica la mejora y reanuda; muerte → "HAS CAÍDO / Llegaste a la oleada 1" → REINTENTAR recarga Main a nivel 1 → MENÚ vuelve a `MainMenuMap`). Barras de vida de enemigos: no hechas (opcional).
  - Flujo: `AWAV_HUD` (`Source/Waves/*/UI/`, BP `Content/Waves/UI/BP_WAV_HUD`, asignado como `HUDClass` en `BP_WAV_GameMode`) crea `WBP_CUW_PrimaryLayout`, mete el HUD en el stack `GameHud`, abre la pantalla de mejora (stack `Modal`) en `OnUpgradeChoicesReady` y, al morir el pawn (`OnDeath`), para las oleadas y a los `GameOverDelay` 2 s abre Game Over (stack `GameMenu`). En el menú, `WBP_CAW_PressAnyKey` (padre `UWAV_Widget_PressAnyKey`, un `IInputProcessor` que no consume la tecla) empuja `Frontend.Widget.MainMenu`.
  - `UFrontendUISubsystem::PushWidgetByTagAsync(PC, WidgetTag, StackTag, OnPushed)` y `HasPrimaryLayout`. Tags nuevos `Frontend.Widget.PlayerHUD / UpgradeSelection / GameOver`; el mapa tag → widget está en `Config/DefaultGame.ini` (`FrontendWidgetMap`, no editable desde Python: editar el .ini y reiniciar el editor). Arreglado `WBP_CUW_PrimaryLayout`: registraba `GameMenu` dos veces y nunca `GameHud`.
  - Clases C++ (`UI/` y `UI/Widgets/`): `UWAV_Widget_ActivatableBase` (`InputMode` Game/GameAndMenu/Menu → `GetDesiredInputConfig`), `UWAV_AttributeWidget` (Attribute/MaxAttribute + `ValueFormat` "{Value} / {Max}", barra y texto opcionales, se ata al ASC del PlayerState), `UWAV_CooldownWidget` (`AbilityTag`, barra/tiempo/nombre/tecla), `UWAV_ButtonBase` (texto + tinte del Border `Background` en hover/press), `UWAV_UpgradeChoiceButton`, `UWAV_Widget_PlayerHUD` (oleada, enemigos, cuenta atrás desde `AWAV_GameMode`), `UWAV_Widget_UpgradeSelection` (`ChoicesPanel`, `ChoiceButtonClass`), `UWAV_Widget_GameOver` (`RetryLevel` vacío = nivel actual, `MenuLevel`), `UWAV_Widget_MainMenu` (`GameLevel`, Salir = `QuitGame`). `bPrintChoicesOnScreen` ahora es false.
  - WBPs: `Content/Waves/UI/WBP_PlayerHUD`, `WBP_HealthBar`, `WBP_XPBar`; `UI/Common/` (`WBP_WAV_Button`, `WBP_WAV_LevelText`, `WBP_WAV_AbilitySlot`, `WBP_WAV_UpgradeChoice`, estilo `BP_WAV_ButtonStyle_Clear`); `UI/Screens/` (`WBP_WAV_MainMenu`, `WBP_WAV_UpgradeSelection`, `WBP_WAV_GameOver`). Textos en español.
  - `DefaultEngine.ini` `[ConsoleVariables] UseTransparentButtonStyleAsDefault=1`: sin ella el SButton interno de los CommonButton creados en runtime usaba el estilo por defecto (fondo gris + 12 px de padding lateral).
  - MCP/UMG: crear widgets con `UMGEditor.WidgetBlueprintEditorSubsystem` (`CreateWidgetBlueprint`, `CreateAndAddWidget`, `CompileWidgetBlueprint`, `ExportWidgetPreviewToPNG`; la vista previa no es fiable para el estilo de botones). Las propiedades de un widget **dentro** de otro WBP no heredan cambios posteriores del CDO: editar la instancia (`/Game/...WBP_X.WBP_X:WidgetTree.<Nombre>`, `w.modify()`) y recompilar. En PIE: `WidgetFinder.WidgetFinderSubsystem` (`StartService`, `Query {request:{query:'text(JUGAR)'}}`) + `WidgetExecutor.WidgetExecutorSubsystem` (`Click {request:{ref}}`, `PressKey`); si una ventana "Message Log" tapa el viewport, cerrarla con `CloseWindow`. Capturas: `SceneCaptureToolset.SceneCaptureToolset.CaptureGameViewport {world:null}` (llamado directamente, no desde Python). Los resultados de `call_tool` en Python se indexan directo (`r['results']`), no siempre llevan `returnValue`.
- [ ] **6. Pulido** — feedback de golpe (FX, camera shake, hitstop), balance de las 10 primeras oleadas, build empaquetado.

Notas: `Aurora_AnimBlueprint` da "Divide by zero" en PIE (preexistente, menor). Mapa de pruebas: `/Game/Waves/Maps/Main` (PlayerStart, NavMesh, 4 `WAV_EnemySpawnPoint`; los enemigos los crea el GameMode). Hay un `Main.umap` duplicado en `Content/Waves/`.

## Chuleta MCP (`unreal-mcp`, editor abierto)

- `call_tool(toolset_name="<Toolset>", tool_name="<Tool>", arguments={...})` — el toolset va **separado**, no `"Toolset.Tool"` solo. Las llamadas son asíncronas: esperar la notificación.
- Leer/editar Blueprints: `BlueprintToolsets.BlueprintDslToolset` → `Read {assetPath:"/Game/...X.X"}` (devuelve `dsl` + `revision`), `Edit {assetPath, revision, edits:[{oldString,newString}]}`, `Schema {assetPath, nodeType}`, `Docs {}` (gramática; leer antes del primer Write). En el DSL `(:\`OnCompleted\` _)` = esa salida conecta con la siguiente sentencia.
- Python: `editor_toolset.toolsets.python_scripting.PythonScriptingTools` → `execute_python {script:{language:"Python", content:"..."}}`; la última expresión es el resultado; admite `await call_tool('Toolset.Tool', **args)` y `await asyncio.sleep()`.
  - Compilar/guardar: `unreal.BlueprintEditorLibrary.compile_blueprint(bp)`, `unreal.EditorAssetLibrary.save_asset(path, only_if_is_dirty=False)`, guardar todo: `unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)`.
  - Cargar mapa: `unreal.EditorLoadingAndSavingUtils.load_map('/Game/Waves/Maps/Main.Main')`. Mundo PIE: `unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_game_world()`.
  - Clase padre de un BP: asset registry tag `ParentClass`.
- PIE: `EditorToolset.EditorAppToolset.StartPIE {options:{warmupSeconds:2}}` / `StopPIE {}`. Input: `InputToolset.InputToolset.ApplyInput {request:{entries:[{action:<IA asset>, value:{x:1,y:0,z:0}}], durationSeconds:0.1}}` (IA en `/Game/Waves/Input/...`).
- Log: `Engine.LogSubsystem.GetLogEntries {pattern:"(Error|Warning)", maxEntries:40, maxCharsPerEntry:300}`.
- Cambios en cabeceras C++ (UCLASS/UPROPERTY/UFUNCTION): guardar todo, pedir al usuario cerrar el editor, compilar con `Build.bat`, reabrir con `Start-Process UnrealEditor.exe "<uproject>"` y esperar al puerto 8000. Solo cambios en .cpp → Live Coding (`LiveCodingToolset`).
