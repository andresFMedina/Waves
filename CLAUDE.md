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
- Usar la skill `unreal-mcp`: meta-herramientas `list_toolsets`, `describe_toolsets`, `describe_tools`, `call_tool`. Toolsets útiles: `BlueprintToolsets.BlueprintToolset` (GetGraph, CompileBlueprint…), `GASToolsets.GameplayAbilityToolset`, `Engine.LogSubsystem` (GetLogEntries), `EditorToolset.AssetToolset`.
- Los 9 Blueprints de habilidades/enemigos compilan limpios en 5.9.

## Código C++ (`Source/Waves`)

- `BaseCharacter` (ASC + atributos, habilidades de inicio, `OnHealthChanged` → `HandleDeath`), `WAV_PlayerCharacter` (ASC vive en `WAV_PlayerState`), `WAV_Enemy` (ASC propio).
- `WAV_PlayerController`: Enhanced Input → activa habilidades por tag (`WavesTags.WavesAbilities.BasicAttack / SpecialAttack / Definitive / Dodge`), definidos en `Utils/GameplayTags`.
- `WAV_SearchForTarget`: IA enemiga en GAS (busca al jugador por tag `Player`, se acerca con `AITask_MoveTo`, ataca con `WavesTags.WavesAbilities.Enemy.Attack`).
- `WAV_Projectile`: actor base con `ProjectileMovementComponent` (sin colisión ni daño en C++).
- Atributos: `WAV_BaseAttributeSet` (Health, MaxHealth), `WAV_PlayerAttributeSet` (+ CurrentExperience, ExperienceForNextLevel, Money).
- Frontend UI con **CommonUI** (sin commitear): `FrontendUISubsystem`, `Widget_PrimaryLayout` (stacks por tag `Frontend.WidgetStack.*`), `WAV_AsyncAction_PushSoftWidget`, `FrontendDeveloperSettings` (mapa `Frontend.Widget.*` → widget). Mapa inicial: `MainMenuMap` con pantalla "Press Any Key".

## Habilidades del jugador (Blueprints en `Content/Waves/AbilitySystem/Abilities/Player`)

| Habilidad | Implementación | Estado |
|---|---|---|
| `GA_BasicAttack` (combo) | `FlipFlop` que alterna `Primary_Attack_B_Montage` / `Primary_Attack_C_Montage` | Funciona; solo 2 golpes alternados, sin ventana de combo real, **sin daño** |
| `GA_SpecialAttack` (proyectil de hielo) | `Primary_Attack_A_Montage` → notify `AN_SpawnIceChunk` → spawnea `BP_WAV_IceChunk` (hijo de `AWAV_Projectile`, malla `SM_Ice_Chunk`) en un socket | Sale disparado, **no aplica daño** |
| `GA_Dodge` | `AM_Dodge` + `ApplyRootMotionConstantForce` en la última dirección de input | Hecho |
| `GA_Definitive` | Solo `PrintString "Hello"` | Placeholder |

## Pendiente / siguiente paso

1. **Daño**: no existe ningún GameplayEffect de daño (`GE_Damage`). Aplicarlo al golpear con el combo y al impactar el hielo (overlap de `BP_WAV_IceChunk`).
2. **Muerte**: `TODO` en `WAV_BaseAttributeSet::PostGameplayEffectExecute` (enviar evento de muerte); `HandleDeath` solo pone `bIsAlive = false`.
3. Combo real (ventana de input / secciones de montaje) si se quiere más de 2 golpes.
4. Habilidad definitiva, `WAV_AttributeWidget` (bind incompleto), menú frontend.
5. `GE_PlayerInitAttributes` tiene 3 modificadores rotos (CurrentExperience, ExperienceForNextLevel, Money → "null modifier attribute"). `BP_WAV_IceChunk` no se destruye nunca.

## Versionado y backups

- Solo **`Content/Waves`** está en git, vía **Git LFS** (`.gitattributes`). El resto de `Content/` (paquetes de Fab: ParagonAurora, FourEvilDragonsPBR, Mutant) sigue ignorado. Guardar los assets en el editor antes de commitear.
- Plan de la v1 por fases en la rama `feature/v1` (fase 0 hecha: fin de `GA_SpecialAttack`, giro de enemigos en C++ `AWAV_Enemy::RotateToTarget_Implementation`, `GetAttributeSet()` en enemigo y jugador).
