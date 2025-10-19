# Datasets Directory

This directory contains training datasets for music generation models.

## Structure

```
datasets/
├── raw/           # Original, unprocessed audio files
├── processed/     # Preprocessed files ready for training
└── README.md      # This file
```

## Dataset Format

### Raw Data
Place your raw audio files in the `raw/` directory:
- Supported formats: WAV, MP3, FLAC
- Recommended sample rate: 44.1kHz or 48kHz
- Any length (will be chunked during preprocessing)

### Processed Data
After running the preprocessor, files will be in `processed/`:
- Format: WAV
- Sample rate: 32kHz (MusicGen standard)
- Normalized amplitude
- Metadata JSON files with descriptions

## Data Organization

Organize your raw data by category:

```
raw/
├── ambient/
│   ├── track1.wav
│   └── track2.wav
├── epic/
│   ├── track1.wav
│   └── track2.wav
└── calm/
    ├── track1.wav
    └── track2.wav
```

## Preprocessing

Run the dataset preprocessor:

```bash
cd ML
python scripts/dataset_preprocessor.py \
    --input_dir datasets/raw \
    --output_dir datasets/processed \
    --sample_rate 32000 \
    --chunk_duration 30
```

## Dataset Size Recommendations

- **Small:** 100-500 tracks (~1-5GB) - Good for testing
- **Medium:** 500-2000 tracks (~5-20GB) - Decent results
- **Large:** 2000+ tracks (20GB+) - Best quality

## Royalty-Free Music Sources

To get started with training data:
- [Freesound](https://freesound.org/)
- [Free Music Archive](https://freemusicarchive.org/)
- [Incompetech](https://incompetech.com/)
- [YouTube Audio Library](https://www.youtube.com/audiolibrary)

**Important:** Ensure you have rights to use any data for training!

## Data Augmentation

The preprocessor can apply augmentation:
- Pitch shifting
- Time stretching
- Volume normalization
- Noise injection

Enable with `--augment` flag.
