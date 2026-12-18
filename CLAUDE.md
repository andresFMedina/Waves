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
| `GA_SpecialAttack` (proyectil de hielo) | `Primary_Attack_A_Montage` → notify `AN_SpawnIceChunk` → spawnea `BP_WAV_IceChunk` (hijo de `AWAV_Projectile`, malla `SM_Ice_Chunk`) en un socket | Sale disparado, **no aplica daño** |
| `GA_Dodge` | `AM_Dodge` + `ApplyRootMotionConstantForce` en la última dirección de input | Hecho |
| `GA_Definitive` | Solo `PrintString "Hello"` | Placeholder |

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
- [ ] **3. Progresión** — enemigo da XP al morir (GE SetByCaller); atributo `Level`; subir de nivel → pausa + elegir 1 de 3 mejoras aleatorias (DataAsset de GEs infinitos: daño, vida máx., cooldown, velocidad).
- [ ] **4. Definitiva y cooldowns** — `GA_Definitive`: montaje ulti de Aurora, en el notify overlap esfera → `GE_Damage` + `GE_Slow` (tag que reduce MaxWalkSpeed). Cooldown GEs para especial, definitiva y esquive.
- [ ] **5. UI (CommonUI)** — HUD (vida, XP/nivel, oleada, enemigos restantes, cooldowns; completar `WAV_AttributeWidget`), pantalla de mejora, Game Over, menú principal (Press Any Key → Jugar/Salir), barras de vida de enemigos (opcional).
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
