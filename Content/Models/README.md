# ONNX Models Directory

This directory contains the ONNX model files for AI music generation.

## Model Files

Place your exported ONNX models here:
- `musicgen_small.onnx` - Small model (~300MB, faster inference)
- `musicgen_medium.onnx` - Medium model (~1.5GB, balanced)
- `musicgen_large.onnx` - Large model (~3.3GB, best quality)

## Download Models

Use the ML scripts to download and export models:
```bash
cd ML/scripts
python download_models.py
python export_to_onnx.py
```

## Model Requirements

- ONNX Runtime compatible
- Optimized for inference
- INT8 quantized versions recommended for production
