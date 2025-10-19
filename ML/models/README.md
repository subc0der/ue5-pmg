# Models Directory

This directory contains trained model files and checkpoints.

## Structure

```
models/
├── checkpoints/    # Training checkpoints
├── final/          # Final trained models
└── README.md       # This file
```

## Model Files

### Checkpoint Files (.pt, .pth)
Training checkpoints saved during the training process:
- Located in `checkpoints/`
- Named with epoch number: `checkpoint_epoch_10.pt`
- Can resume training from these

### ONNX Files (.onnx)
Optimized models for inference in Unreal Engine:
- Export to `../Content/Models/` for use in UE5
- Optimized for performance
- INT8 quantized versions available

## Model Variants

### MusicGen Small
- Size: ~300MB (ONNX)
- Best for: Real-time generation, quick iterations
- Quality: Good for background music
- VRAM: 4GB+

### MusicGen Medium
- Size: ~1.5GB (ONNX)
- Best for: Balanced quality and performance
- Quality: High-quality music
- VRAM: 8GB+

### MusicGen Large
- Size: ~3.3GB (ONNX)
- Best for: Highest quality, offline generation
- Quality: Best possible output
- VRAM: 12GB+

## Downloading Pre-trained Models

```bash
# From Hugging Face
python scripts/download_models.py --model facebook/musicgen-small --output models/

# Or manually download from:
# https://huggingface.co/facebook/musicgen-small
# https://huggingface.co/facebook/musicgen-medium
# https://huggingface.co/facebook/musicgen-large
```

## LoRA Adapters

LoRA (Low-Rank Adaptation) adapters are lightweight fine-tuning files:
- Size: 50-200MB
- Applied on top of base models
- Faster training than full fine-tuning
- Multiple adapters can be swapped

## Model Management

### Keep Models Organized
```
models/
├── checkpoints/
│   └── run_2024_01_15/
│       ├── checkpoint_epoch_5.pt
│       └── checkpoint_epoch_10.pt
├── final/
│   ├── my_custom_model.pt
│   └── my_custom_model_lora.pt
└── onnx/
    ├── musicgen_small.onnx
    └── my_custom_model.onnx
```

### Model Version Control
Consider using Git LFS or DVC for large model files:

```bash
# With Git LFS
git lfs track "*.onnx"
git lfs track "*.pt"

# With DVC
dvc add models/final/my_model.pt
git add models/final/my_model.pt.dvc
```

## Exporting Models

After training, export to ONNX:

```bash
python scripts/export_to_onnx.py \
    --model_path models/final/my_model.pt \
    --output_path ../Content/Models/my_model.onnx \
    --optimize \
    --quantize int8
```

## Model Performance

| Model | Size | VRAM | Generation Time (30s) |
|-------|------|------|-----------------------|
| Small | 300MB | 4GB | ~10s |
| Medium | 1.5GB | 8GB | ~20s |
| Large | 3.3GB | 12GB | ~40s |

*Times are approximate on RTX 3080*
