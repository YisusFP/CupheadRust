# Accion 24: `SlimeLevelSlime.airDeath_cr`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 487, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `airDeath_cr`
- **Parametros/Clips referenciados en C#:** `Continue`

## Codigo C# exacto
```csharp
	private IEnumerator airDeath_cr()
	{
		velocityY = Mathf.Min(0f, velocityY);
		while (base.transform.position.y > onGroundY)
		{
			velocityY -= gravity * CupheadTime.FixedDelta * hitPauseCoefficient();
			base.transform.AddPosition(0f, velocityY * CupheadTime.FixedDelta * hitPauseCoefficient());
			yield return new WaitForFixedUpdate();
		}
		base.transform.SetPosition(null, onGroundY);
		float screenShakeCoefficient = 2.5f;
		CupheadLevelCamera.Current.Shake(5f * screenShakeCoefficient, 0.2f * screenShakeCoefficient);
		dustPrefab.Create(base.transform.position);
		shadow.enabled = false;
		base.animator.SetTrigger("Continue");
	}
```
