#!/usr/bin/env python3
"""
Dataset Preprocessor
Preprocesses audio files for MusicGen training
"""

import argparse
import os
import json
from pathlib import Path
from tqdm import tqdm
import librosa
import soundfile as sf
import numpy as np


def parse_args():
    """Parse command line arguments"""
    parser = argparse.ArgumentParser(description="Preprocess audio dataset for MusicGen training")

    parser.add_argument(
        "--input_dir",
        type=str,
        required=True,
        help="Directory containing raw audio files"
    )
    parser.add_argument(
        "--output_dir",
        type=str,
        required=True,
        help="Directory to save preprocessed files"
    )
    parser.add_argument(
        "--sample_rate",
        type=int,
        default=32000,
        help="Target sample rate (MusicGen uses 32kHz)"
    )
    parser.add_argument(
        "--chunk_duration",
        type=float,
        default=30.0,
        help="Duration of each audio chunk in seconds"
    )
    parser.add_argument(
        "--normalize",
        action="store_true",
        help="Normalize audio amplitude"
    )
    parser.add_argument(
        "--augment",
        action="store_true",
        help="Apply data augmentation"
    )
    parser.add_argument(
        "--formats",
        nargs="+",
        default=["wav", "mp3", "flac"],
        help="Audio formats to process"
    )

    return parser.parse_args()


def load_audio(file_path, target_sr=32000):
    """
    Load audio file and resample to target sample rate

    Args:
        file_path: Path to audio file
        target_sr: Target sample rate

    Returns:
        audio: Audio samples as numpy array
        sr: Sample rate
    """
    try:
        audio, sr = librosa.load(file_path, sr=target_sr, mono=True)
        return audio, sr
    except Exception as e:
        print(f"Error loading {file_path}: {e}")
        return None, None


def normalize_audio(audio):
    """
    Normalize audio to [-1, 1] range

    Args:
        audio: Audio samples

    Returns:
        Normalized audio
    """
    max_val = np.abs(audio).max()
    if max_val > 0:
        audio = audio / max_val
    return audio


def chunk_audio(audio, sr, chunk_duration=30.0):
    """
    Split audio into fixed-duration chunks

    Args:
        audio: Audio samples
        sr: Sample rate
        chunk_duration: Duration of each chunk in seconds

    Returns:
        List of audio chunks
    """
    chunk_samples = int(chunk_duration * sr)
    chunks = []

    for i in range(0, len(audio), chunk_samples):
        chunk = audio[i:i + chunk_samples]

        # Only keep chunks that are full length
        if len(chunk) == chunk_samples:
            chunks.append(chunk)

    return chunks


def augment_audio(audio, sr):
    """
    Apply data augmentation to audio

    Args:
        audio: Audio samples
        sr: Sample rate

    Returns:
        List of augmented audio variations
    """
    augmented = [audio]  # Original

    # Pitch shift: +/- 2 semitones
    for n_steps in [-2, 2]:
        pitched = librosa.effects.pitch_shift(audio, sr=sr, n_steps=n_steps)
        augmented.append(pitched)

    # Time stretch: 0.9x and 1.1x
    for rate in [0.9, 1.1]:
        stretched = librosa.effects.time_stretch(audio, rate=rate)
        # Trim or pad to original length
        if len(stretched) > len(audio):
            stretched = stretched[:len(audio)]
        else:
            stretched = np.pad(stretched, (0, len(audio) - len(stretched)))
        augmented.append(stretched)

    return augmented


def process_file(input_path, output_dir, args):
    """
    Process a single audio file

    Args:
        input_path: Path to input audio file
        output_dir: Directory to save processed files
        args: Processing arguments

    Returns:
        Number of chunks created
    """
    # Load audio
    audio, sr = load_audio(input_path, args.sample_rate)
    if audio is None:
        return 0

    # Normalize
    if args.normalize:
        audio = normalize_audio(audio)

    # Chunk audio
    chunks = chunk_audio(audio, sr, args.chunk_duration)

    # Augment if requested
    if args.augment:
        augmented_chunks = []
        for chunk in chunks:
            augmented_chunks.extend(augment_audio(chunk, sr))
        chunks = augmented_chunks

    # Save chunks
    base_name = Path(input_path).stem
    chunks_saved = 0

    for idx, chunk in enumerate(chunks):
        # Create output filename
        output_name = f"{base_name}_chunk_{idx:03d}.wav"
        output_path = os.path.join(output_dir, output_name)

        # Save audio
        sf.write(output_path, chunk, sr)

        # Create metadata JSON
        metadata = {
            "original_file": str(input_path),
            "chunk_index": idx,
            "duration": args.chunk_duration,
            "sample_rate": sr,
            "augmented": args.augment
        }

        metadata_path = output_path.replace('.wav', '.json')
        with open(metadata_path, 'w') as f:
            json.dump(metadata, f, indent=2)

        chunks_saved += 1

    return chunks_saved


def main():
    """Main preprocessing function"""
    args = parse_args()

    print("=" * 60)
    print("Audio Dataset Preprocessor")
    print("=" * 60)
    print(f"Input Directory: {args.input_dir}")
    print(f"Output Directory: {args.output_dir}")
    print(f"Sample Rate: {args.sample_rate} Hz")
    print(f"Chunk Duration: {args.chunk_duration}s")
    print(f"Normalize: {args.normalize}")
    print(f"Augment: {args.augment}")
    print("=" * 60)

    # Create output directory
    os.makedirs(args.output_dir, exist_ok=True)

    # Find all audio files
    audio_files = []
    for ext in args.formats:
        audio_files.extend(Path(args.input_dir).rglob(f"*.{ext}"))

    print(f"\nFound {len(audio_files)} audio files")

    # Process all files
    total_chunks = 0
    for file_path in tqdm(audio_files, desc="Processing files"):
        chunks = process_file(str(file_path), args.output_dir, args)
        total_chunks += chunks

    print(f"\n✓ Processing complete!")
    print(f"Total chunks created: {total_chunks}")
    print(f"Output directory: {args.output_dir}")

    # Create dataset info file
    dataset_info = {
        "num_files": len(audio_files),
        "num_chunks": total_chunks,
        "sample_rate": args.sample_rate,
        "chunk_duration": args.chunk_duration,
        "normalized": args.normalize,
        "augmented": args.augment
    }

    info_path = os.path.join(args.output_dir, "dataset_info.json")
    with open(info_path, 'w') as f:
        json.dump(dataset_info, f, indent=2)

    print(f"Dataset info saved to: {info_path}")


if __name__ == "__main__":
    main()
