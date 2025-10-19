# UE5-PMG: Procedural Music Generator for Unreal Engine 5

[![License](https://img.shields.io/github/license/yourusername/ue5-pmg)](LICENSE)
[![UE5](https://img.shields.io/badge/UE5-5.3%2B-blue)](https://www.unrealengine.com/)
[![Marketplace](https://img.shields.io/badge/Fab-Marketplace-green)](https://www.fab.com/)

AI-powered procedural music generation directly in Unreal Engine 5. Generate royalty-free, adaptive soundtracks without leaving the editor.

## Features

- **Text-to-Music Generation** - Describe your music in words
- **Real-time Adaptation** - Music responds to gameplay
- **Stem Separation** - Mix individual instrument layers
- **Local Inference** - No internet required
- **Easy Integration** - Blueprint & C++ support

## Quick Start

### Prerequisites
- Unreal Engine 5.3+
- 16GB RAM minimum
- GPU with 8GB+ VRAM (recommended)
- 5GB free disk space

### Installation

1. Clone the repository:
```bash
git clone https://github.com/yourusername/ue5-pmg.git
```

2. Copy to your project's Plugins folder:
```bash
cp -r ue5-pmg /YourProject/Plugins/
```

3. Download model files:
```bash
cd Plugins/UE5-PMG/ML
python scripts/download_models.py
```

4. Rebuild your project

## Documentation

- [Installation Guide](docs/installation.md)
- [User Manual](docs/user-manual.md)
- [API Reference](docs/api-reference.md)
- [Training Custom Models](docs/training.md)

## Usage Examples

### Blueprint
```cpp
// Simple music generation
Generate Music Simple
  Prompt: "Epic battle music"
  Duration: 30.0
→ Sound Wave
```

### C++
```cpp
USoundWave* Music = UPMGBlueprintLibrary::GenerateMusic(
    World, 
    "Peaceful ambient forest", 
    60.0f
);
```

## Contributing

Contributions are welcome! Please read our [Contributing Guide](CONTRIBUTING.md).

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file.

## Acknowledgments

- AudioCraft team for MusicGen
- Unreal Engine community
- Contributors and testers

## Support

- [Documentation](https://github.com/yourusername/ue5-pmg/wiki)
- [Issues](https://github.com/yourusername/ue5-pmg/issues)
- [Discussions](https://github.com/yourusername/ue5-pmg/discussions)
