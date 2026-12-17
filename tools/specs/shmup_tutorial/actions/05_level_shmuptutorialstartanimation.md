# Accion 05: `ShmupTutorialLevel.shmupTutorialStartAnimation_cr`

- **Archivo C#:** `ShmupTutorialLevel.cs` (linea 84, base `Level`)
- **Metodos incluidos:** `shmupTutorialStartAnimation_cr`
- **Parametros/Clips referenciados en C#:** `StartAnimation`

## Codigo C# exacto
```csharp
	private IEnumerator shmupTutorialStartAnimation_cr()
	{
		yield return CupheadTime.WaitForSeconds(this, waitForAnimationTime);
		canvasAnimator.SetTrigger("StartAnimation");
	}
```
