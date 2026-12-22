Overview:

A standalone C program for low-level grayscale image segmentation on raw binary images (`324x268`, `image268x324`), exporting segmented maps to `region_output.raw` and `superpixel_output.raw`.
Segmentation Methods

* **4-Connected Region Growing:** Expands a single seed `(0, 0)` using a BFS queue and a running intensity-mean threshold (`THRESHOLD = 20`) to label connected regions.
* **Intensity K-Means Quantization:** Groups pixel intensities into `K_CLUSTERS = 5` over `10` iterations using uniformly initialized centroids and maps cluster assignments to quantized grayscale levels.

Technical Notes
* **File & Dimension Assumptions:** Fixed dimensions (`ROWS = 324`, `COLUMNS = 268`) and raw 8-bit binary I/O require matching input dimensions without header parsing.
* **Algorithmic Scope:** K-Means operates purely on pixel intensity rather than spatial coordinates (unlike SLIC superpixels), and `region_grow` uses stack-allocated queue arrays sized to `ROWS * COLUMNS`.
