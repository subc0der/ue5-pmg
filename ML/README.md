# Machine Learning Directory

This directory contains all ML-related files for training, exporting, and managing music generation models.

## Directory Structure

```
ML/
├── datasets/           # Training datasets
├── models/            # Trained model files
├── scripts/           # Python scripts for training and export
└── requirements.txt   # Python dependencies
```

## Setup

### 1. Create Python Environment

```bash
cd ML
python -m venv venv

# On Windows:
venv\Scripts\activate

# On Linux/Mac:
source venv/bin/activate
```

### 2. Install Dependencies

```bash
pip install -r requirements.txt
```

## Scripts

### train_musicgen_lora.py
Trains a LoRA (Low-Rank Adaptation) model on custom music data using MusicGen as the base model.

Usage:
```bash
python scripts/train_musicgen_lora.py \
    --dataset_path datasets/your_dataset \
    --output_dir models/output \
    --epochs 10 \
    --batch_size 4
```

### export_to_onnx.py
Exports trained models to ONNX format for use in Unreal Engine.

Usage:
```bash
python scripts/export_to_onnx.py \
    --model_path models/your_model \
    --output_path ../Content/Models/model.onnx \
    --optimize
```

### dataset_preprocessor.py
Preprocesses audio datasets for training.

Usage:
```bash
python scripts/dataset_preprocessor.py \
    --input_dir datasets/raw \
    --output_dir datasets/processed \
    --sample_rate 32000
```

## Model Training Workflow

1. **Prepare Dataset**
   ```bash
   python scripts/dataset_preprocessor.py --input_dir datasets/raw --output_dir datasets/processed
   ```

2. **Train LoRA Model**
   ```bash
   python scripts/train_musicgen_lora.py --dataset_path datasets/processed --output_dir models/checkpoints
   ```

3. **Export to ONNX**
   ```bash
   python scripts/export_to_onnx.py --model_path models/checkpoints/best --output_path ../Content/Models/musicgen.onnx
   ```

4. **Test in UE5**
   - Copy the ONNX file to your UE5 project's Content/Models directory
   - Use the PMG Blueprint nodes to test generation

## Hardware Requirements

- **Minimum:** 16GB RAM, NVIDIA GPU with 8GB VRAM
- **Recommended:** 32GB RAM, NVIDIA GPU with 12GB+ VRAM
- CUDA 11.8 or later

## Troubleshooting

See the main project [Troubleshooting Guide](../ue5_pmg_setup_prompts.md) for common issues and solutions.
