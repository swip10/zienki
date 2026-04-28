# Installation Guide - Zienki Dependencies

Complete installation instructions for all required dependencies on Ubuntu/Debian.

## Prerequisites

Zienki requires several scientific computing libraries for parallel execution. This guide covers Ubuntu/Debian systems.

## Quick Installation (Ubuntu/Debian)

### One-Command Installation

Copy and paste this in your terminal:

```bash
sudo apt-get update && sudo apt-get install -y \
  openmpi-bin libopenmpi-dev \
  libmumps-dev libmetis-dev \
  libeigen3-dev cmake build-essential
```

This installs all **required** packages (takes 5-10 minutes depending on internet speed).

### Optional Packages (for visualization and mesh generation)

```bash
sudo apt-get install paraview gmsh
```

## Verification

After installation, verify everything is working:

```bash
# Check MPI compiler
mpicc --version
# Should output something like: icc (ICC) 2021.3.0

# Check MPI executor
mpiexec --version
# Should output MPI version info

# Check MUMPS is available
pkg-config --list-all | grep mumps
# Should output: mumps (or similar)
```

If all three commands work, **you're ready to build and run Zienki**.

## Detailed Dependency Explanation

### Required Dependencies

#### 1. **OpenMPI** (Message Passing Interface)
```bash
sudo apt-get install openmpi-bin libopenmpi-dev
```
- **Why**: Enables distributed memory parallelization across multiple CPU cores and machines
- **Size**: ~50-100 MB
- **Files**: Provides `mpicc`, `mpicxx`, `mpirun` commands

#### 2. **MUMPS** (Sparse Direct Solver)
```bash
sudo apt-get install libmumps-dev
```
- **Why**: High-performance direct solver for sparse linear systems with MPI support
- **Size**: ~30-50 MB
- **Provides**: Parallel sparse matrix factorization and solving

#### 3. **METIS/ParMETIS** (Graph Partitioning)
```bash
sudo apt-get install libmetis-dev
```
- **Why**: Optimal mesh partitioning for distributed assembly and load balancing
- **Size**: ~10-20 MB
- **Provides**: Graph-based mesh decomposition for MPI processes

#### 4. **Eigen3** (Linear Algebra)
```bash
sudo apt-get install libeigen3-dev
```
- **Why**: Fast header-only C++ linear algebra library
- **Size**: ~5-10 MB
- **Note**: Used for local element matrix computations

#### 5. **CMake** (Build System)
```bash
sudo apt-get install cmake build-essential
```
- **Why**: Configures and compiles Zienki with automatic dependency detection
- **Size**: ~50-100 MB
- **Includes**: GCC/G++, Make, and other build tools

### Optional Dependencies

#### **ParaView** (Visualization)
```bash
sudo apt-get install paraview
```
- **Why**: Visualize VTK output files (.vtu) with color plots, isosurfaces, etc.
- **Size**: ~100-200 MB
- **Alternative**: VisIt, Gmsh (basic), MayaVi

#### **Gmsh** (Mesh Generation)
```bash
sudo apt-get install gmsh
```
- **Why**: Generate and modify geometric meshes (the examples use pre-made meshes)
- **Size**: ~30-50 MB

## Installation for Other Linux Distributions

### Fedora/RHEL/CentOS

```bash
# Install dependencies
sudo dnf install openmpi-devel mumps-devel metis-devel eigen3-devel cmake gcc-c++

# Optional: Visualization and mesh generation
sudo dnf install paraview gmsh

# Note: You may need to load OpenMPI module:
module load mpi/openmpi-x86_64
```

### Arch Linux

```bash
# Install dependencies
sudo pacman -S openmpi mumps metis eigen cmake

# Optional packages
sudo pacman -S paraview gmsh
```

### Ubuntu 22.04+ / Debian 12+

Same as the main guide above - all packages are available in standard repositories.

### Ubuntu 20.04 / Debian 11

```bash
sudo apt-get update && sudo apt-get install -y \
  openmpi-bin libopenmpi-dev \
  libmumps-5 libmumps-dev \
  libmetis5 libmetis-dev \
  libeigen3-dev cmake build-essential
```

## Troubleshooting Installation

### Problem: "Could NOT find MPI" error

**Solution:**
```bash
# Reinstall MPI
sudo apt-get install --reinstall openmpi-bin libopenmpi-dev

# Verify installation
which mpicc
which mpiexec
```

### Problem: "MUMPS not found" error

**Solution:**
```bash
# Install and verify
sudo apt-get install libmumps-dev
pkg-config --modversion mumps
```

### Problem: "Too many packages" - let me install only essentials

**Minimal installation (MPI only, no visualization):**
```bash
sudo apt-get install openmpi-bin libopenmpi-dev libmumps-dev libmetis-dev
```

### Problem: apt-get permission denied

**Solution:**
Make sure you use `sudo` for all installation commands:
```bash
sudo apt-get update
sudo apt-get install ...
```

### Problem: Connection timeout during download

**Solution:**
```bash
# Try different mirror
sudo sed -i 's/archive.ubuntu.com/mirror.example.com/g' /etc/apt/sources.list

# Or just retry
sudo apt-get update
sudo apt-get install ...
```

## Installation Verification Script

Create this script as `verify_install.sh`:

```bash
#!/bin/bash
echo "Verifying Zienki dependencies..."
echo

errors=0

# Check MPI
if ! command -v mpicc &> /dev/null; then
    echo "✗ MPI compiler (mpicc) not found"
    ((errors++))
else
    echo "✓ MPI compiler found: $(mpicc --version | head -1)"
fi

if ! command -v mpiexec &> /dev/null; then
    echo "✗ MPI executor (mpiexec) not found"
    ((errors++))
else
    echo "✓ MPI executor found: $(mpiexec --version | head -1)"
fi

# Check CMake
if ! command -v cmake &> /dev/null; then
    echo "✗ CMake not found"
    ((errors++))
else
    echo "✓ CMake found: $(cmake --version | head -1)"
fi

# Check libraries
if ! pkg-config --exists mumps; then
    echo "✗ MUMPS library not found"
    ((errors++))
else
    echo "✓ MUMPS library found"
fi

if ! pkg-config --exists metis; then
    echo "✗ METIS library not found"
    ((errors++))
else
    echo "✓ METIS library found"
fi

# Compiler
if ! command -v g++ &> /dev/null; then
    echo "✗ C++ compiler (g++) not found"
    ((errors++))
else
    echo "✓ C++ compiler found: $(g++ --version | head -1)"
fi

echo
if [ $errors -eq 0 ]; then
    echo "✅ All dependencies installed correctly!"
    exit 0
else
    echo "❌ $errors missing dependency/dependencies"
    exit 1
fi
```

Run it:
```bash
chmod +x verify_install.sh
./verify_install.sh
```

## Next Steps

After successful installation, proceed to build and run examples:

```bash
cd /home/loic/Documents/FE_softs/zienki/tests

# Build solver
./run_examples.sh build

# Run examples
./run_examples.sh poiseuille
./run_examples.sh thermal

# Visualize
./run_examples.sh viz-p
```

## Additional Resources

- **OpenMPI Documentation**: https://www.open-mpi.org/doc/
- **MUMPS Homepage**: http://mumps.enseeiht.fr/
- **METIS Documentation**: http://glaros.dtc.umn.edu/gkheler/metis/
- **Eigen3 Documentation**: https://eigen.tuxfamily.org/

## Support

If installation fails:

1. Check your Ubuntu/Debian version: `lsb_release -a`
2. Run the verification script: `./verify_install.sh`
3. Check available packages: `apt-cache search mumps`
4. Read troubleshooting section above

---

**Last Updated**: April 17, 2026  
**Status**: ✅ Complete for Ubuntu 20.04+  
**Time to Install**: 5-15 minutes (depending on internet speed)
