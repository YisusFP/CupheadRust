# Accion 18: `SlimeLevelSlime.Transform`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 411, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `Transform`

## Codigo C# exacto
```csharp
	public void Transform()
	{
		wantsToTransform = true;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_small_slime`
- **Estado `Transform`** -> clip `anim_level_slime_small_slime_transform` (7.5000s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SmallTransformAudio` -> sfx=['slime_small_transform'], 2.5000s `QuestionMarksOn`, 6.1667s `QuestionMarksOff`, 6.5000s `TurnBig`
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:80.0 -> 4.2083s:80.0 -> 4.2917s:80.0 -> 4.8333s:160.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:75.0 -> 4.2083s:75.0 -> 4.2917s:75.0 -> 4.8333s:130.0
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:0.0 -> 7.4583s:0.0
  - Collider `SpikerParent` `localPosition`: 0.0000s:(0,70) -> 2.5000s:(-156.2,197) -> 3.4167s:(-156.2,197) -> 4.2917s:(-156.2,197) -> 4.8333s:(-209,226.4) -> 6.1667s:(-209,226.4)
  - Collider `SpikerParent (1)` `localPosition`: 0.0000s:(0,70) -> 2.5000s:(0,313) -> 3.4167s:(0,313) -> 4.2917s:(0,313) -> 4.4167s:(0,430.1) -> 4.6250s:(0,484.7) -> 4.8333s:(0,403.02) -> 6.1667s:(0,403.02)
  - Collider `SpikerParent (2)` `localPosition`: 0.0000s:(0,70) -> 2.5000s:(156.2,197) -> 3.4167s:(156.2,197) -> 4.2917s:(156.2,197) -> 4.8333s:(209,226.4) -> 6.1667s:(209,226.4)
  - Sprites: 226 cuadros: slime_jump_0001 .. lg_slime_idle_0002
