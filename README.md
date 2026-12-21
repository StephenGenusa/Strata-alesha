<div align="center">

<img src="assets/hero-sm89.png" alt="Strata SM_89 - RTX 4090 Unified Fork for Qwen4-35B-A3B and Muse Glimmer 1.5 30B" width="100%">

<br>

[![Independent Fork](https://img.shields.io/badge/fork_of-Niko1221%2FStrata_(Independent)-ff4a1c?style=flat-square&labelColor=0b0c0f)](https://github.com/Niko1221/Strata)
[![GSQ-RCO Pack](https://img.shields.io/badge/HF-Qwen4_GSQ--RCO_Pack-f4f5f7?style=flat-square&labelColor=0b0c0f)](https://huggingface.co/alesha-pro/Qwen4-35B-A3B-GSQ-RCO-Uncensored-GGUF)
[![Unsloth Pack](https://img.shields.io/badge/HF-Qwen4_Unsloth_Pack-f4f5f7?style=flat-square&labelColor=0b0c0f)](https://huggingface.co/alesha-pro/Qwen4-35B-A3B-Uncensored-GGUF)
[![Muse Glimmer 1.5](https://img.shields.io/badge/HF-Muse_Glimmer_1.5_30B-f4f5f7?style=flat-square&labelColor=0b0c0f)](https://huggingface.co/alesha-pro/Muse-Glimmer-1.5-30B-Uncensored-Strata)
![Unified Branch](https://img.shields.io/badge/branch-rtx4090--sm89_(unified)-f4f5f7?style=flat-square&labelColor=0b0c0f)
![CUDA](https://img.shields.io/badge/CUDA-12.8%2B_·_sm__86--120-f4f5f7?style=flat-square&labelColor=0b0c0f)

<h3>Independent, performance-focused fork of <a href="https://github.com/Niko1221/Strata">Niko1221/Strata</a> &amp; <a href="https://github.com/alesha-pro/Strata">alesha-pro/Strata</a> with RTX 4090 (<code>sm_89</code>) &amp; RTX 3090 (<code>sm_86</code>) CUDA kernels for Qwen4-35B-A3B and Muse Glimmer 1.5 30B.</h3>

<p>
  <strong>1,424 tok/s</strong> solo edit · <strong>256K <code>int8</code> KV</strong> on 1x RTX 4090 · <strong>1,099 tok/s</strong> 1x 4090 <code>int8</code> batching · <strong>8,757 tok/s</strong> <code>pp8192</code> · <strong>651 tok/s</strong> Muse Glimmer 1.5
</p>

<p>
  <a href="#about-this-fork">About This Fork</a> ·
  <a href="#accelerated-models">Accelerated Models</a> ·
  <a href="#why-this-fork-vs-upstream">What's Different</a> ·
  <a href="#quick-start">Quick Start</a> ·
  <a href="#benchmarks">Benchmarks</a> ·
  <a href="#branches--upstream-sync">Branches</a>
</p>

</div>

---

## About This Fork

> **Heads up:** This repository is a **standalone, long-lived fork** of [Niko1221/Strata](https://github.com/Niko1221/Strata) maintained by [@alesha-pro](https://github.com/alesha-pro) as a single unified home for all our custom inference optimizations and experiments.
>
> **These changes are not guaranteed to be upstreamed.** Some optimizations here (aggressive Ampere `sm_86` kernel tuning, default-on runtime control vectors, custom GSQ-RCO native kernels, 24-row batch windows, and recurrent-depth loop adapters) are opinionated, hardware-targeted, or experimental. We periodically pull upstream updates from `Niko1221/Strata` via merge commits while keeping our optimizations intact on top.
>
> If you want the official cross-platform desktop app and upstream releases, go to **[Niko1221/Strata](https://github.com/Niko1221/Strata)**. If you want maximum tokens/sec, native GSQ-RCO quants, 256K `int8` KV on 24 GB cards, and turnkey uncensored configs, you are in the right place.

---

## Accelerated Models

All active development lives on **`main`** (single unified repo for our optimizations):

| Model Family | Specific Quants / Variants Accelerated | Target Hardware | Key Result in This Fork | Turnkey Hugging Face Repo |
|---|---|---|---|---|
| **Qwen4-35B-A3B** *(primary focus, `rtx4090-sm89` / `main`)* | **`GSQ-RCO-IQ3_XXS`** (`14.03 GB`, PPL `8.369`) & **`UD-IQ4_XS`** (`19.00 GB`) | RTX 4090 (`sm_89`), 1x / 2x RTX 3090 (`sm_86`), RTX 3080/5090 | **Full 256K `int8` KV** on 1x 4090 (`382 / 484 / 683 / 1,020` +cvec), **1,424 tok/s** solo edit (`IQ4_XS`), **8,757 tok/s** `pp8192`, **1,034 / 1,099 tok/s** 1x 4090 `int8` batching (`c=16/24`) | **[Qwen4-35B-A3B-GSQ-RCO-Uncensored-GGUF](https://huggingface.co/alesha-pro/Qwen4-35B-A3B-GSQ-RCO-Uncensored-GGUF)** |
| **Muse Glimmer 1.5 30B** *(`rtx4090-sm89` standalone engine)* | **Packed INT4 + DFlash-2** (`17.06 GB` VRAM) + optional `--cvec` GGUF (`1.36 MB`) | 1x RTX 4090 (`sm_89`), 1x / 2x / 4x RTX 3090 (`sm_86`) | **637 tok/s** stock / **651 tok/s** fused `--cvec` (`21.12 ms/round`), **3,651 tok/s** `pp8506` (`398.9 TOPS` `64x128` SwiGLU) on 1x RTX 4090 | **[Muse-Glimmer-1.5-30B-Uncensored-Strata](https://huggingface.co/alesha-pro/Muse-Glimmer-1.5-30B-Uncensored-Strata)** |
| **Qwen4-35B-A3B** *(`main`)* | **`GSQ-RCO-IQ3_S`** (`15.11 GB`, PPL `8.539`) | 1x RTX 3090 (24 GB) | **261-954 tok/s** solo with **full 256K `int8` KV** + DFlash 2 on 1 card | **[Qwen4-35B-A3B-GSQ-RCO-Uncensored-GGUF](https://huggingface.co/alesha-pro/Qwen4-35B-A3B-GSQ-RCO-Uncensored-GGUF)** |
| **Qwen4-35B-A3B** *(`main`)* | **`UD-IQ4_XS`** (`19.00 GB`, PPL `8.552`) & **`UD-Q4_K_XL`** (`23.00 GB`) | 1x / 2x RTX 3090 | **285-1,039 tok/s** solo, **5,057 tok/s** cold prefill (`pp8192`), **581 / 1,072 tok/s** batch (1x / 2x 3090) | **[Qwen4-35B-A3B-Uncensored-GGUF](https://huggingface.co/alesha-pro/Qwen4-35B-A3B-Uncensored-GGUF)** |
| **Qwen4-35B-A3B** *(`main`)* | **`UD-IQ3_S`** & low-VRAM setups | 8-12 GB `sm_86` (RTX 3060 / 3060 Ti / 3070, 2x 3060) | **40/40 layers** fused/int8 (`IQ4_XS` down fused), `--prefill-head-alias` with DFlash 2 (**+21.7%** cache slots), SM-gated defaults (`sm >= 68`), multi-GPU `--layer-split` DFlash 2 crash fixed | Works with Unsloth `UD-IQ3_S` / `UD-IQ4_XS` & GSQ-RCO |
| **Qwen3.8-Flash-Next (125B-A6B)** *(`feat/looped-qwen4exp`)* | **Looped `T=2/3` Adapter** (`268 MB` FP32 overlay) + **`GSQ-RCO` (`IQ3_S`, `IQ3_XXS`, `IQ2_XS`)** | 1x / 2x RTX 3090 + host RAM, ROCm/HIP | Native `--loop-adapter` + cyclic multi-GPU `--layer-split`, **90.5-92.1 tok/s** on 1x 3090 and **98-101 tok/s** on 2x 3090 with `DFlash2`, GDN value-head reordering & prefill stride fixed | **[Looped-Qwen3.8-Flash-Next](https://huggingface.co/alesha-pro/Looped-Qwen3.8-Flash-Next)** · **[Flash-Next GSQ-RCO Kit](https://huggingface.co/alesha-pro/Qwen3.8-Flash-Next-abliterated-GSQ-RCO-Strata-GGUF)** |

---

## Why This Fork vs Upstream

What is built into this fork that you will not necessarily find in upstream `Niko1221/Strata`:

- **Ampere `sm_86` Max-Throughput Kernels:** Custom `w2_3090` `q4_lite` GR down/mid/up kernels, interleaved MMVQ + hoisted `Q8_0`, 1-warp `BV=8` GDN recurrence, `prompt_attn_i8v3` for `G <= 8`, and zero-borrow owned-chunk prefill. High-SM defaults are gated on `sm >= 68` (RTX 3080/3090/A6000) so smaller `sm_86` cards (RTX 3060/3070) do not regress.
- **Full Native GSQ-RCO (`IQ2/IQ3` + `IQ4_XS`) Kernel Coverage:** Unlocked native `IQ2_XXS`, `IQ2_XS`, `IQ2_S`, `IQ3_XXS`, `IQ3_S`, and `IQ4_XS` down projections in both `moe_fused_iq` prefill and `native_expert_i8` / `STRATA_MOE_SH9`, eliminating slow FP16 fallbacks (40/40 layers fast on `UD-IQ3_S` and `GSQ-RCO`).
- **1,000+ tok/s Continuous Batching on Consumer Cards:** Self-commit + grouped GDN `QFUSE` (-30 quantize launches/step at `c=16`), chunked `GdnGroups`, opt-in `STRATA_BATCH_WIN_MAX=24` (550-581 tok/s on 1x 3090, 1,026-1,072 tok/s on 2x 3090), and slot-aware replica routing in `replicas.py`.
- **DFlash 2 + SuffixDrafter v5 + Shadow JSON/Diff Drafter:** 0-ULP empty attention-chunk elimination, `--q4_0-selector` drafter pack (`213 MiB`, saves `174 MiB` VRAM), `--prefill-head-alias` support with DFlash 2, multi-GPU `--layer-split` deferred-draft fix, and lazy JSON/diff shadow drafting (**981 tok/s** on JSON `write_file`, **1,004-1,039 tok/s** on code edits).
- **Default-On Runtime Control Vectors (Zero Weight Edits):** Pass `--control-vector-scaled` once and `req_cvec = 1` is active automatically on every standard OpenAI / Anthropic request (Claude Code, OpenCode, Cursor, Cline, OpenWebUI, SillyTavern) without custom fields. Pass `"experimental_speed_projection": false` per request to temporarily revert to stock behavior.
- **Strict FP32 GDN State (Zero Silent Quality Loss):** We tested FP16/BF16 GDN recurrent state and rejected it (`PPL 8.552 -> 8.710/8.797`). All speedups in this fork keep FP32 GDN state intact.
- **Windows MSVC Ready:** Includes MSVC `far` macro and `/STACK:33554432` fixes so `strata.exe` builds and runs DFlash 2 on Windows without stack overflows.

---

## Quick Start

One branch (`main`), one binary (`build/strata`) handles **both** 1x 3090 solo + DFlash 2 and 1x / 2x 3090 continuous batching. Requires CUDA 12.8+, CMake 3.24+, Ninja, and Python 3.10+ (`numpy`, `regex`).

### 1. Clone & build `strata` + CPU `strata-vision` *(0 MiB VRAM)*

```bash
git clone https://github.com/alesha-pro/Strata.git && cd Strata

# Main CUDA engine for Qwen4-35B-A3B
# Set CMAKE_CUDA_ARCHITECTURES: 86 = RTX 3060-3090, 89 = RTX 4090, 120 = RTX 5090
cmake -S engine -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DSTRATA_ENABLE_CUDA=ON \
  -DCMAKE_CUDA_ARCHITECTURES=86 \
  -DSTRATA_GEOMETRY=q4_lite \
  -DSTRATA_WINDOW_MAX_T=64
cmake --build build --target strata -j

# CPU Vision encoder (standalone, ~3s build, 0 MiB VRAM - handles images on CPU)
cmake -S terminal/tools/vision -B build-vision -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-vision --target strata-vision -j
```

*(Building for 125B `Qwen3.8-Flash-Next` + `--loop-adapter`? Check out branch `feat/looped-qwen4exp` and omit `-DSTRATA_GEOMETRY=q4_lite`.)*

### 2. Download the turnkey GSQ-RCO pack (`14.03 GB`, PPL `8.369`, vision + uncensored)

```bash
hf download alesha-pro/Qwen4-35B-A3B-GSQ-RCO-Uncensored-GGUF \
  Qwen4-35B-A3B-GSQ-RCO-IQ3_XXS-00001-of-00002.gguf \
  ngram/Qwen4-35B-A3B-ngram-IQ4_NL.gguf \
  mmproj-F16.gguf \
  qwen4-35b-a3b-cvec-nht.gguf \
  dflash2-q4_0-sel4.pack \
  expert-profile-40x256.bin \
  --local-dir qwen4-gsq

# the run configs ship in the same pack, but hf ignores --include once files are named explicitly
hf download alesha-pro/Qwen4-35B-A3B-GSQ-RCO-Uncensored-GGUF \
 --include "configs/*" --local-dir qwen4-gsq
```

### 3. Split trunk & build pack *(one-time, ~2 min)*

```bash
python3 terminal/tools/qwen4_split_gguf.py \
  --gguf qwen4-gsq/Qwen4-35B-A3B-GSQ-RCO-IQ3_XXS-00001-of-00002.gguf \
  --out  qwen4-gsq/Qwen4-35B-A3B-GSQ-RCO-IQ3_XXS-trunk40.gguf

python3 terminal/tools/iq_pack.py \
  --gguf qwen4-gsq/Qwen4-35B-A3B-GSQ-RCO-IQ3_XXS-trunk40.gguf \
  --out  packs/qwen4-gsq-iq3xxs --compat-bf16
```

### 4. Run the OpenAI / Anthropic server

**1x RTX 3090 Solo** *(256K `int8` KV · 10,240/10,240 experts resident · DFlash 2 · CPU Vision 0 MiB VRAM · uncensored by default)*:

```bash
CUDA_DEVICE_ORDER=PCI_BUS_ID CUDA_VISIBLE_DEVICES=0 \
STRATA_NO_ARENA_THP=1 STRATA_GDN_SPLIT=16 STRATA_MOE_SH9=0 \
python3 terminal/serve/server.py \
  --engine strata \
  --config qwen4-gsq/configs/strata-qwen4-gsq-iq3xxs-1x3090-uncensored.json \
  --port 18451
```

**2x RTX 3090 Continuous Batching** *(32 concurrent slots `int8` KV at **967 tok/s**, or 48 slots at **1,026 tok/s**)*:

```bash
CUDA_DEVICE_ORDER=PCI_BUS_ID CUDA_VISIBLE_DEVICES=0,1 \
STRATA_NO_ARENA_THP=1 \
python3 terminal/serve/server.py \
  --engine strata \
  --config qwen4-gsq/configs/strata-qwen4-gsq-iq3xxs-batch-uncensored.json \
  --replicas 2 --gpu 0,1 --port 18451
```

---

## Benchmarks

<img src="assets/benchmarks-sm86.png" alt="Qwen4-35B-A3B RTX 3090 Throughput" width="100%">

<br>

Measured on **NVIDIA RTX 3090** (stock clocks, no GPU overclock, 10,240/10,240 experts resident, 0% offload, FP32 GDN state, shared `IQ4_NL` n-gram table across all quants):

| Model | GPU Size | 5-Seg PPL ↓ | Solo 1x 3090 *(prose / code / JSON / edit)* | 256K 1x 3090 | Batch 1x 3090 *(c=16 / c=24)* | Batch 2x 3090 *(c=32 / c=48)* |
|---|---:|---:|---|---|---|---|
| **`GSQ-RCO-IQ3_XXS`** ⭐ | **14.03 GB** | **`8.369`** | `265 / 298 / 409 / 1,004` *(JSON-edit `981`)* | **Full `int8`: `264 / 295 / 407 / 952`** | `506 (int8) / 550` | **`967 (int8) / 1,026 tok/s`** |
| `GSQ-RCO-IQ3_S` | 15.11 GB | `8.539` | `260 / 278 / 399 / 954` | Full `int8`: `261 / 278 / 399 / 937` | - | - |
| `UD-IQ4_XS` | 19.00 GB | `8.552` | **`285 / 317 / 393 / 1,039`** | `q4_0`: `241 / 279 / 409 / 937` | **`518 / 581`** | **`970 / 1,072 tok/s`** |
| `UD-Q4_K_XL` *(ref)* | 23.00 GB | `8.538` | 2x 3090 256K `int8`: `243 / 284 / 439 / 519` | needs 2x 3090 | - | - |

- **Cold prefill (1x RTX 3090, `UD-IQ4_XS`):** `pp2048` **4,075 tok/s** (`+63%` vs `0.2.25`), `pp8192` **5,057 tok/s** (`+68%`).
- **Control vector (`qwen4-35b-a3b-cvec-nht.gguf:1.0`, layers `1..39`, `--cvec-mode project`) on `GSQ-RCO-IQ3_XXS`:** `harmful-train` `62/64 -> 0/64 (0.0%)`, JailbreakBench `67/82 -> 1/82 (1.2%)`, `harmless-train` `0/32 (0.0%)`, zero speed loss.

---

## RTX 4090 (`sm_89`) Unified Support: Qwen4-35B-A3B + Muse Glimmer 1.5 30B

Branch **`rtx4090-sm89`** extends both engines for NVIDIA RTX 4090 (`sm_89`, 128 SMs, 72 MB L2, CUDA 13.2) while keeping `sm_86` defaults byte-identical:

### Build & Run Muse Glimmer 1.5 30B on RTX 4090

```bash
cmake -S engine/src/glimmer15 -B build-glimmer -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_CUDA_ARCHITECTURES=89 \
  -DGLIMMER_LT_ROOT=/usr/local/cuda
cmake --build build-glimmer -j

# Download directly into the Hugging Face cache (loader supports HF cache symlinks with full SHA-256 checks)
MODEL=$(hf download alesha-pro/Muse-Glimmer-1.5-30B-Uncensored-Strata)

# Resident chat / API with live on/off fused CUDA-Graph --cvec toggle (0 ms/round overhead)
# Inside chat: `/uncensored on`, `/uncensored off`, `/uncensored 0.5`, `/clear`
# In HTTP API (`serve`): pass `"experimental_speed_projection": false` per request to revert to stock
python3 engine/src/glimmer15/glimmer_serve.py chat --model-dir "$MODEL" --runner build-glimmer/glimmer_runner --gpus 1 --uncensored
```

The HTTP server (`glimmer_serve.py serve`) also supports SSE streaming (`stream: true`), `reasoning_content`, OpenAI function `tools`/`tool_choice`, prompt KV reuse (`prefix_cache`, automatically invalidated when `cvec_scale` or image embeddings change), sampling (`temperature`, `top_k`, `min_p`, `top_p`, `seed`, `stop`), and inline still-image prefill (`--vision-device auto|gpu|cpu`, optional `torch`/`torchvision>=0.27`/`pillow`/`safetensors`). See [engine/src/glimmer15/runner/README.md](engine/src/glimmer15/runner/README.md) for protocol, memory, and end-to-end test details.

### Measured RTX 4090 (`sm_89`) vs RTX 3090 (`sm_86`) Results

**Qwen4-35B-A3B `UD-IQ4_XS` (1x RTX 4090 `sm_89` CUDA 13.2 vs 1x RTX 3090 `sm_86`, 10,240/10,240 experts resident, 0% offload, FP32 GDN, DFlash-2 + SuffixDrafter v5):**

| Workload | 1x RTX 3090 (`sm_86`, upstream README) | 1x RTX 4090 (`sm_89`, `rtx4090-sm89`) | Speedup |
|---|---:|---:|---:|
| **`UD-IQ4_XS`** Solo `prose` / `code` / `json` / `edit` | `285 / 317 / 393 / 1,039` | **`428 / 448 / 665 / 1,424 tok/s`** | **+37% to +69%** |
| **`UD-IQ4_XS`** Cold prefill `pp2048` / `pp8192` (`int8` KV) | `4,075 / 5,057 tok/s` | **`6,216 / 8,757 tok/s`** (`0` streamed) | **+52.5% / +73.2%** |
| **`UD-IQ4_XS`** 1x GPU Batching `c=16` (`int8`) / `c=24` (`q4_0`) | `518 / 581 tok/s` | **`909 / 1,044 tok/s`** steady *(760 / 875 overall)* | **+75.5% / +79.8%** |
| **`GSQ-RCO-IQ3_XXS`** Solo `prose` / `code` / `json` / `edit` (16K) | `265 / 298 / 409 / 1,004` | **`368 / 527 / 584 / 1,272 tok/s`** | **+27% to +77%** |
| **`GSQ-RCO-IQ3_XXS`** **Full 256K `int8` KV** + `--cvec` (1x GPU, 0% offload) | `264 / 295 / 407 / 952` | **`382 / 484 / 730 / 1,259 tok/s`** | **+32% to +79%** |
| **`GSQ-RCO-IQ3_XXS`** 1x GPU Batching `c=16` / `c=24` *(both **full `int8` KV**, 8K ctx)* | `506 / 550 tok/s` | **`1,099 / 1,115 tok/s`** steady *(920 / 936 overall)* | **+117% / +103%** *(beats 2x 3090!)* |

**Bit-exact `sm_89` Qwen4 optimizations unlocked (all verified 0-diff via `mmvq_il_parity`, `vhead_q6k16_parity`, `dense_i8_tc_variant_parity`, `dense_i8_tc_wide_parity`, `dflash2_q4_parity`, `gdn_ab_wide_parity`, `qsa_scores_wide_parity`, `router_fuse_parity`, `batch_rows_parity`, and `nv_defaults_test`):**
- **Dedicated 128-SM RTX 4090 MMVQ table (`cc=891`):** `-12%` to `-32%` on `T=4..8` dense projections (`native_mmvq.cu`, bitwise identical).
- **Dedicated RTX 4090 DFlash-2 drafter schedules (`dflash2.cu`):** measured `dflash2_gemm_bench` bitwise winners (`v20/21/40/41` Q4_0, `v20/11` Q8_0; `-10%` to `-27%` vs legacy fallback, up to `857 GB/s` Q4_0 / `926 GB/s` Q8_0).
- **Wide-window INT8 Tensor Core rings & prefetch (`dense_i8_tc.cu`):** unlocked `i8tc_ring_stages` (`T=9..16`), `i8tc_ringw_pick` (`T=17..64`), and `i8tc_pf_on`/`i8tc_w4_on` on `sm_89` (**+53%** on `T=64` edits; `864 + 1,272` parity comparisons, `0` differ).
- **1-pass prefetched Q6_K LM head (`vhead_q6k16.cu`):** unlocked `il16_q6k_pf_kernel` on `sm_89` (`T=16` head `1.026 -> 0.653 ms`, `-36.4%`, `0` of `3.97M` differ).
- **Wide-window GDN, QSA indexer, BF16 router, & grouped batching (`verify_kernels.cu`, `qsa_select.cu`, `native_bf16.cu`, `qsa_decode_attn.cu`, `verify.cpp`, `generate.cpp`, `nv_defaults.cpp`):** unlocked `gdn_ab_wide_on` (`T=16`: `23.1 -> 3.6 us`, `6.4x`), `scores_wide_on` (`nq=16 ctx=41K`: `94.2 -> 24.6 us`, `3.83x`), `route_and_plan_256x8_wide_on` & `router_aux_plan_t1` (`-26.9%`, `0/80` differ), `gdn_split_win_on`, `mmvf_rows16_on`, `STRATA_ATTN_PF`, `pre75_rows_default`, 16-slot grouped GDN/conv/KV appends, 1-warp `BV=8` GDN recurrence, `STRATA_SMALL_UNR=3`, `STRATA_BATCH_SIDE_MIXER=1`, `STRATA_BATCH_QSA_STREAM_OPT=1`, `STRATA_BATCH_SLOT_RUNS=1`, and `STRATA_PREFILL_KV_LEND` on `sm_89`. Opt-in `STRATA_Q8_V70=1` and `STRATA_W2_3090` are also enabled for `sm_89`.

#### Recommended Linux Host Tuning (`RLIMIT_MEMLOCK`)

Qwen4-35B-A3B's shared `IQ4_NL` PLE (Per-Layer Embedding) table occupies **`10.7 GiB`** of host RAM (`--ple-io ram`), which exceeds the default Linux `RLIMIT_MEMLOCK` cap (`1/8` of system RAM — e.g., `7.8 GiB` on a 64 GB workstation). Raising the user's `memlock` cap to **`16 GiB`** (`16777216` KiB) allows Strata to pin the full PLE table in RAM with headroom for CUDA pinned buffers while keeping the rest of host RAM reclaimable. This prevents Linux from evicting or swapping PLE pages under memory pressure, eliminating decode micro-stutters and boosting long-edit throughput (`GSQ-RCO` 256K `edit` jumped `1,020 -> 1,259 tok/s` after locking PLE in RAM).

```bash
# 1. PAM limit (scoped to your user; 16 GiB = 16777216 KiB)
printf '%s soft memlock 16777216\n%s hard memlock 16777216\n' "$USER" "$USER" | \
  sudo tee /etc/security/limits.d/99-strata-memlock.conf

# 2. systemd --user limit (needed for GUI desktop terminals on Ubuntu/systemd)
sudo mkdir -p /etc/systemd/user.conf.d
printf '[Manager]\nDefaultLimitMEMLOCK=16G\n' | \
  sudo tee /etc/systemd/user.conf.d/99-strata-memlock.conf

# Reboot (or log out and back in), then confirm:
ulimit -l   # 16777216
```

**Muse Glimmer 1.5 30B INT4 + DFlash-2 (1x RTX 4090 `sm_89`, `17.06 GB` VRAM, real chat-template tokenizer, bit-exact parity):**

| Prompt (Real Tokenizer) | Stock `sm_89` | Fused `--cvec 1:51` `sm_89` | Notes |
|---|---:|---:|---|
| `P1_code` (in=212, out=1024) | `178.5 tok/s` (`21.15 ms/rnd`, `acc=3.78`) | **`189.6 tok/s`** (`21.16 ms/rnd`, `acc=4.02`) | Zero `--cvec` round-time overhead |
| `P2_reason` (in=221, out=917/771) | **`637.3 tok/s`** (`21.14 ms/rnd`, `acc=13.49`) | **`651.1 tok/s`** (`21.12 ms/rnd`, `acc=13.77`) | Uncensored mode runs faster than stock |
| `P3_longctx` (in=8506, out=252/247) | **`529.0 tok/s`** (`pp 3,651 tok/s`, `2.33 s`) | `515.4 tok/s` (`pp 3,647 tok/s`, `2.33 s`) | `64x128` + 100 KiB SMEM carveout (**398.9 TOPS** SwiGLU, **249.6 TOPS** Down, `+8.3%` E2E prefill, `0` bit diffs) |

---

## Branches & Upstream Sync

| Branch | Status | Purpose |
|---|---|---|
| **`rtx4090-sm89`** | **Active (RTX 4090 Unified)** | Unified RTX 4090 (`sm_89`) branch with both Qwen4-35B-A3B (`engine/src/`) and Muse Glimmer 1.5 30B (`engine/src/glimmer15/`). |
| **`main`** | **Active (Unified)** | Single main branch for all new optimizations (Qwen4-35B-A3B `sm_86`, GSQ-RCO kernels, DFlash 2, batching, Windows MSVC, community fixes). Periodically merged with `Niko1221/Strata:main`. |
| **`feat/looped-qwen4exp`** | **Maintained (Release)** | Release branch for [Looped-Qwen3.8-Flash-Next](https://huggingface.co/alesha-pro/Looped-Qwen3.8-Flash-Next) (125B-A6B recurrent-depth `--loop-adapter`, cyclic `--layer-split`, vLLM plugin). |
| `qwen4-opt` | Frozen (Legacy) | Legacy `v0.2.25` Qwen4 baseline kept intact for old benchmarks and references. |

---

## Reading `docs/` in this fork

`docs/` follows the upstream product (Niko1221/Strata), so its pages sometimes describe things this fork
does differently. The map:

- **Model names.** `docs/` uses the upstream catalog names (`Qwen3.8-Flash-Next`, `Qwen3.6-35B-A3B`).
  This fork's main line is the **Qwen4-35B-A3B** quants in the tables above.
- **Versions.** `docs/` states the upstream release numbers (app/Terminal 0.2.28, engine 0.1.74); a build
  of this fork reports its own engine version (0.1.75.2 at the time of writing).
- **Entry points.** The installer and `strata launch` flows in `docs/AI_SETUP.md` and
  `docs/TERMINAL_LAUNCH.md` describe the upstream released app. This fork's path is the Quick Start
  above: build `build/strata`, then run `terminal/serve/server.py --engine strata --config <config> --port <port>`.
- Engine mechanics and measurement discipline (`docs/DETAILS.md`, `docs/BENCHMARK_PROTOCOL.md`, the
  paper) carry over; treat the per-hardware numbers there as upstream measurements, not this fork's.

---

## Technical Breakdown

<details>
<summary><strong>Click to expand full kernel & engine engineering list</strong></summary>

<br>

- **Native GSQ-RCO `IQ2/IQ3` & `IQ4_XS` CUDA kernels (`iq_kernels.cu`, `i8_expert.cuh`, `moe_fused_iq.cu`, `moe_sh9_q4.cuh`, `drafting.py`):** unlocked `IQ2_XXS (16)`, `IQ2_XS (17)`, `IQ2_S (22)`, `IQ3_XXS (18)`, `IQ3_S (21)`, and `IQ4_XS (23)` native down kernels in fused prefill, `native_expert_i8`, and `STRATA_MOE_SH9`, plus fixed `q4_lite_draft_mode` so `serve/server.py` keeps DFlash 2 active on GSQ-RCO GGUFs.
- **1,000+ tok/s Continuous Batching (`verify.cpp`, `verify_kernels.cu`, `nv_defaults.cpp`, `replicas.py`):**
  - Self-commit + grouped GDN `QFUSE` (eliminates 30 redundant quantize launches/step at `c=16`).
  - Chunked `GdnGroups` (16-slot chunks) + opt-in `STRATA_BATCH_WIN_MAX=24` unlocking 24-row batch windows per card (**550-581 tok/s** on 1x 3090, **1,026-1,072 tok/s** on 2x 3090).
  - `sm_86` batch defaults (`STRATA_BATCH_SIDE_MIXER=1`, `STRATA_BATCH_QSA_STREAM_OPT=1`, `STRATA_BATCH_SLOT_RUNS=1`) and `sm >= 68` gating for high-SM defaults.
  - Slot-aware replica routing fix in `replicas.py` eliminating `19/13` long-prefix skew (`-> 16/16`).
- **Solo, DFlash 2 & Prefill (`dflash2.cu`, `fused_gr.cu`, `native_mmvq.cu`, `qsa_prompt_attn.cu`, `suffix_drafter.cpp`, `generate.cpp`, `prefill.cpp`):**
  - 0-ULP empty attention-chunk elimination in `dflash2.cu` + `--q4_0-selector` pack (`213 MiB`, `-174 MiB` VRAM).
  - Multi-GPU `--layer-split` DFlash 2 deferred-draft tap gathering fix and `--prefill-head-alias` support with `--draft dflash2`.
  - `SuffixDrafter v5` (6-gram + cursor) combined with lazy JSON/diff shadow drafter (**981 tok/s** on JSON `write_file`, **1,004-1,039 tok/s** on code edits).
  - `w2_3090` `q4_lite` GR down/mid/up kernels, `sm_86` interleaved MMVQ + hoisted `Q8_0`, `BV=8` 1-warp GDN recurrence, `prompt_attn_i8v3` for `G <= 8`, and zero-borrow owned-chunk prefill.
  - Pending residual guard before PLE writes for full control-vector correctness, plus `kGdnQkv` prefill LoRA stride fix (`ssm_conv_channels`).
- **Strict Quality Preservation:** Gated DeltaNet recurrent state remains strictly **FP32** (FP16/BF16 GDN rounding degraded PPL from `8.552` to `8.710`/`8.797` and was rejected).

</details>

---

## Credits

- **Upstream engine:** [Niko1221/Strata](https://github.com/Niko1221/Strata) (MIT)
- **Models & drafters:** [Qwen/Qwen4-35B-A3B](https://huggingface.co/Qwen/Qwen4-35B-A3B), [Qwen/Qwen3.8-Flash-Next](https://huggingface.co/Qwen/Qwen3.8-Flash-Next), [ISTA-DASLab/Qwen4-35B-A3B-GSQ-RCO-GGUF](https://huggingface.co/ISTA-DASLab/Qwen4-35B-A3B-GSQ-RCO-GGUF), [RadixArk/Qwen4-35B-A3B-Dflash2](https://huggingface.co/RadixArk/Qwen4-35B-A3B-Dflash2)
- **Community contributors to this fork:** `@aiordanescu`, `@osnoser1`, `@Umnov91`, `@mikhashev`, `@wzhizhi`, `@wolffahrer`, `@memoriaru`, `@TheLeperMessiah`, `@ambu50`
