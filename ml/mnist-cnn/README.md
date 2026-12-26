# MNIST CNN in PyTorch

A small two-layer convolutional neural network for handwritten-digit classification. It trains on the official 60,000-image MNIST training split and evaluates after each epoch on the separate 10,000-image test split.

## Reproduce

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
python train.py --epochs 2 --batch-size 128
```

The first run downloads MNIST through `torchvision` into `data/`. The script uses CUDA when available, otherwise CPU; it fixes the random seed to 2026 and writes `metrics.json`. The committed [run metrics](results/metrics.json) were measured on CPU with PyTorch 2.16.0+cpu and torchvision 0.29.2+cpu, batch size 128:

| Epoch | Training loss | Test accuracy |
| --- | ---: | ---: |
| 1 | 0.31365 | 96.64% |
| 2 | 0.08300 | **97.99%** |

The reported accuracy is on the MNIST test set; it is not a validation score or a guarantee for a repeat run on another machine. The model and evaluation loop are in [`train.py`](train.py).
