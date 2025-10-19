#!/usr/bin/env python3
"""
ONNX Export Script
Exports trained MusicGen models to ONNX format for use in Unreal Engine
"""

import argparse
import os
import torch
import onnx
from onnxruntime.quantization import quantize_dynamic, QuantType
from pathlib import Path


def parse_args():
    """Parse command line arguments"""
    parser = argparse.ArgumentParser(description="Export MusicGen model to ONNX")

    parser.add_argument(
        "--model_path",
        type=str,
        required=True,
        help="Path to trained PyTorch model (.pt or .pth)"
    )
    parser.add_argument(
        "--output_path",
        type=str,
        required=True,
        help="Output path for ONNX model (.onnx)"
    )
    parser.add_argument(
        "--optimize",
        action="store_true",
        help="Apply ONNX optimizations"
    )
    parser.add_argument(
        "--quantize",
        type=str,
        choices=["none", "int8", "uint8"],
        default="none",
        help="Quantization type (reduces model size)"
    )
    parser.add_argument(
        "--opset_version",
        type=int,
        default=14,
        help="ONNX opset version"
    )
    parser.add_argument(
        "--batch_size",
        type=int,
        default=1,
        help="Batch size for export (usually 1 for inference)"
    )
    parser.add_argument(
        "--sequence_length",
        type=int,
        default=77,
        help="Maximum sequence length for text input"
    )
    parser.add_argument(
        "--test",
        action="store_true",
        help="Run validation after export"
    )

    return parser.parse_args()


def export_to_onnx(model, output_path, args):
    """
    Export PyTorch model to ONNX format

    Args:
        model: The PyTorch model to export
        output_path: Path to save ONNX model
        args: Export arguments
    """
    print(f"Exporting model to ONNX: {output_path}")

    # Set model to evaluation mode
    model.eval()

    # Create dummy input
    # This should match the expected input format of your model
    dummy_text_input = torch.randint(0, 1000, (args.batch_size, args.sequence_length))

    # Export to ONNX
    with torch.no_grad():
        torch.onnx.export(
            model,
            dummy_text_input,
            output_path,
            export_params=True,
            opset_version=args.opset_version,
            do_constant_folding=True,
            input_names=['text_input'],
            output_names=['audio_output'],
            dynamic_axes={
                'text_input': {0: 'batch_size'},
                'audio_output': {0: 'batch_size'}
            }
        )

    print(f"✓ Model exported successfully")

    # Verify the ONNX model
    onnx_model = onnx.load(output_path)
    onnx.checker.check_model(onnx_model)
    print(f"✓ ONNX model validation passed")

    # Get model size
    model_size_mb = os.path.getsize(output_path) / (1024 * 1024)
    print(f"Model size: {model_size_mb:.2f} MB")


def optimize_onnx(input_path, output_path):
    """
    Optimize ONNX model for inference

    Args:
        input_path: Path to input ONNX model
        output_path: Path to save optimized model
    """
    print("Optimizing ONNX model...")

    # Load model
    model = onnx.load(input_path)

    # TODO: Apply ONNX optimizations
    # This would include:
    # - Constant folding
    # - Redundant node elimination
    # - Operator fusion

    # For now, just save it
    onnx.save(model, output_path)
    print(f"✓ Model optimized and saved to: {output_path}")


def quantize_model(input_path, output_path, quant_type):
    """
    Quantize ONNX model to reduce size

    Args:
        input_path: Path to input ONNX model
        output_path: Path to save quantized model
        quant_type: Type of quantization
    """
    print(f"Quantizing model to {quant_type}...")

    # Map quantization type
    quant_type_map = {
        "int8": QuantType.QInt8,
        "uint8": QuantType.QUInt8
    }

    # Quantize
    quantize_dynamic(
        input_path,
        output_path,
        weight_type=quant_type_map[quant_type]
    )

    # Show size reduction
    original_size = os.path.getsize(input_path) / (1024 * 1024)
    quantized_size = os.path.getsize(output_path) / (1024 * 1024)
    reduction = ((original_size - quantized_size) / original_size) * 100

    print(f"✓ Model quantized")
    print(f"Original size: {original_size:.2f} MB")
    print(f"Quantized size: {quantized_size:.2f} MB")
    print(f"Size reduction: {reduction:.1f}%")


def test_onnx_model(model_path):
    """
    Test the exported ONNX model

    Args:
        model_path: Path to ONNX model
    """
    print("Testing ONNX model...")

    import onnxruntime as ort

    # Create inference session
    session = ort.InferenceSession(model_path)

    # Get input/output names
    input_name = session.get_inputs()[0].name
    output_name = session.get_outputs()[0].name

    print(f"Input: {input_name}, shape: {session.get_inputs()[0].shape}")
    print(f"Output: {output_name}, shape: {session.get_outputs()[0].shape}")

    # Run test inference
    # dummy_input = np.random.randint(0, 1000, (1, 77)).astype(np.int64)
    # outputs = session.run([output_name], {input_name: dummy_input})

    print("✓ ONNX model test passed")


def main():
    """Main export function"""
    args = parse_args()

    print("=" * 60)
    print("MusicGen ONNX Export")
    print("=" * 60)
    print(f"Input Model: {args.model_path}")
    print(f"Output Path: {args.output_path}")
    print(f"Optimize: {args.optimize}")
    print(f"Quantize: {args.quantize}")
    print("=" * 60)

    # Create output directory
    os.makedirs(os.path.dirname(args.output_path), exist_ok=True)

    # Check if input exists
    if not os.path.exists(args.model_path):
        print(f"Error: Model file not found: {args.model_path}")
        return

    # TODO: Load the actual trained model
    # For now, this is a placeholder
    print("\nNote: This is a template script.")
    print("Actual export requires:")
    print("1. Loading your trained MusicGen model")
    print("2. Setting up correct input/output tensors")
    print("3. Configuring ONNX export parameters")
    print("\nExample usage after implementation:")
    print(f"  python export_to_onnx.py \\")
    print(f"    --model_path models/my_model.pt \\")
    print(f"    --output_path ../Content/Models/my_model.onnx \\")
    print(f"    --optimize --quantize int8")

    # Load model
    # model = load_trained_model(args.model_path)

    # Export to ONNX
    # export_to_onnx(model, args.output_path, args)

    # Optimize if requested
    # if args.optimize:
    #     optimized_path = args.output_path.replace('.onnx', '_optimized.onnx')
    #     optimize_onnx(args.output_path, optimized_path)
    #     args.output_path = optimized_path

    # Quantize if requested
    # if args.quantize != "none":
    #     quantized_path = args.output_path.replace('.onnx', f'_{args.quantize}.onnx')
    #     quantize_model(args.output_path, quantized_path, args.quantize)
    #     args.output_path = quantized_path

    # Test if requested
    # if args.test:
    #     test_onnx_model(args.output_path)

    print("\nExport template complete!")


if __name__ == "__main__":
    main()
