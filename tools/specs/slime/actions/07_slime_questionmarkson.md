# Accion 07: `SlimeLevelSlime.QuestionMarksOn`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 156, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `QuestionMarksOn`
- **Parametros/Clips referenciados en C#:** `IsOn`

## Codigo C# exacto
```csharp
	private void QuestionMarksOn()
	{
		Animator[] array = questionMarks;
		foreach (Animator animator in array)
		{
			animator.transform.SetScale(base.transform.localScale.x);
			animator.SetBool("IsOn", true);
			animator.GetComponent<Collider2D>().enabled = true;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_question_mark_a`
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Loop`** -> clip `anim_level_slime_question_mark_a_loop` (0.1667s, loop=True, fps=24, speed=1)
  - Sprites: 8 cuadros: a_slime_question_mark_0005 .. a_slime_question_mark_0006
- **Estado `End`** -> clip `anim_level_slime_question_mark_a_end` (0.1667s, loop=True, fps=24, speed=1)
  - Sprites: 8 cuadros: a_slime_question_mark_0004 .. a_slime_question_mark_0001
- **Estado `Start`** -> clip `anim_level_slime_question_mark_a_start` (0.1667s, loop=False, fps=24, speed=1)
  - Sprites: 8 cuadros: a_slime_question_mark_0001 .. a_slime_question_mark_0004
- **Transiciones:**
  - `Off` -> `Start` [inmediata] si IsOn(1:0)
  - `Loop` -> `End` [inmediata] si IsOn(2:0)
  - `End` -> `Off` [exit=1.0000] si (sin condicion)
  - `Start` -> `Loop` [exit=1.0000] si (sin condicion)
