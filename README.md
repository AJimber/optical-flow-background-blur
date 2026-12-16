# Optical Flow Background Blur

A C++ computer vision application for selective background blurring in video streams using dense optical flow, morphological operations and temporal foreground modeling with OpenCV.

## Features

- Dense optical flow estimation using the Farneback algorithm.
- Motion-based foreground and background segmentation.
- Configurable Box and Gaussian smoothing filters.
- Optical flow magnitude thresholding.
- Morphological dilation for foreground mask refinement.
- Rectangular, cross-shaped and elliptical structuring elements.
- Temporal mask modeling using running averages.
- Selective background blurring while preserving foreground details.
- Support for video files and live camera streams.
- Interactive parameter adjustment through graphical trackbars.
- Independent visualization of intermediate processing stages.

## Processing Pipeline

The application performs the following processing stages:

1. **Grayscale conversion:** Convert input frames to grayscale.
2. **Optical flow estimation:** Compute dense optical flow between input frames using the Farneback algorithm.
3. **Magnitude computation:** Calculate the magnitude of the optical flow vectors.
4. **Foreground segmentation:** Apply a threshold to identify regions containing apparent motion.
5. **Morphological processing:** Refine the foreground mask using dilation.
6. **Temporal modeling:** Update the foreground mask using a running average.
7. **Background blurring:** Apply a Box or Gaussian smoothing filter.
8. **Image composition:** Combine the original and blurred frames using the foreground mask.

```text
Input Video
     |
Grayscale Conversion
     |
Dense Optical Flow
     |
Magnitude Computation
     |
Magnitude Thresholding
     |
Morphological Dilation
     |
Temporal Mask Modeling
     |
Background Blurring and Composition
     |
Output Frame
```

## Configurable Parameters

| Parameter | Description | Default |
|---|---|---|
| `blur_type` | Smoothing filter: 0 = Box, 1 = Gaussian. | 0 |
| `blur_r` | Smoothing filter radius. | 5 |
| `th` | Optical flow magnitude threshold. | 2.0 |
| `ste_r` | Morphological dilation radius. | 3 |
| `ste_type` | Structuring element: 0 = Rectangle, 1 = Cross, 2 = Ellipse. | 2 |
| `alpha` | Temporal memory weight of the foreground mask. | 0.2 |
| `c_width` | Requested camera frame width. | 640 |
| `c_height` | Requested camera frame height. | 480 |

The main processing parameters can also be modified interactively during execution.

## Temporal Foreground Modeling

A running average introduces temporal memory into the foreground mask:

```text
M_current = alpha * M_previous + (1 - alpha) * M_new
```

Higher alpha values increase temporal persistence, helping preserve foreground regions when movement temporarily stops.

## Visualization

The application provides five graphical windows:

| Window | Purpose |
|---|---|
| FLOW MAGNITUDE | Normalized optical flow magnitude. |
| MASK | Computed foreground mask. |
| ORIGINAL | Original input frame. |
| BLURRING | Final image with selective background blurring. |
| PARAMETERS | Interactive processing parameter controls. |

## Technologies

- C++
- OpenCV
- CMake
- Dense optical flow
- Mathematical morphology
- Digital image processing

## Requirements

- C++11-compatible compiler.
- OpenCV with video processing and graphical interface support.
- CMake 3.10 or later.

## Build

Compile the project from the root directory:

```bash
cmake -S . -B build
cmake --build build
```

## Usage

Process a video file:

```bash
./build/blur_background data/video.mp4
```

Process a live camera stream:

```bash
./build/blur_background --is_camera 0
```

Run with custom processing parameters:

```bash
./build/blur_background --blur_type=1 --blur_r=10 --th=0.5 --ste_r=5 --alpha=0.8 data/video.mp4
```

Display all available command-line options:

```bash
./build/blur_background --help
```

Video files are replayed automatically when playback reaches the end.

Press `Esc` to exit the application.

## Input Data

The application supports external video files and live camera input. Video files can be placed in the `data/` directory.

Input videos are not included in the repository.

## Applications

- Video conferencing.
- Motion-based foreground extraction.
- Selective background blurring.
- Video preprocessing.
- Motion analysis.

## Limitations

Foreground segmentation relies on apparent motion rather than semantic object recognition.

The technique assumes a predominantly static background and may be affected by camera movement, background activity, low-texture regions or prolonged foreground inactivity.

## License

This project is distributed under the MIT License. See the `LICENSE` file for details.