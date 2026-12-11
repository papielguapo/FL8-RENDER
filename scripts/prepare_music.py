from pathlib import Path
import soundfile as sf
import numpy as np
root = Path(__file__).resolve().parents[1]
audio, rate = sf.read(root / "Installer/assets/music.ogg", dtype="float32", always_2d=True)
peak = float(np.max(np.abs(audio)))
if peak > 0:
    audio *= (1 - 1 / 32768) / peak
sf.write(root / "Installer/assets/music.wav", audio, rate, subtype="PCM_16")
print(f"Music: {rate} Hz, {len(audio)/rate:.3f} seconds, PCM16 normalized to 0 dBFS")
