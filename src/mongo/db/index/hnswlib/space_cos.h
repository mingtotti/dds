#pragma once
#include "hnswlib.h"

namespace hnswlib {

static float
NormScalarProduct(const void *pVect1v, const void *pVect2v, const void *qty_ptr) {
    size_t qty = *((size_t *) qty_ptr);
    float *pVect1 = (float *) pVect1v;
    float *pVect2 = (float *) pVect2v;
    static const float eps = std::numeric_limits<float>::min() * 2;

    float sum = 0;
    float norm1 = 0;
    float norm2 = 0;

    for (size_t i = 0; i < qty; i++) {
      norm1 += pVect1[i] * pVect1[i];
      norm2 += pVect2[i] * pVect2[i];
      sum += pVect1[i] * pVect2[i];
    }

    if (norm1 < eps || norm2 < eps) {
      // Issue #321, let's make computation scikitlearn-compatible,
      // We return 0 if at least one vector has nearly zero norm,
      // to be compatible with sklearn
      return 0;
    }
    /*
     * Sometimes due to rounding errors, we get values > 1 or < -1.
     * This throws off other functions that use scalar product, e.g., acos
     */
    return std::max<float>(-1.0, std::min<float>(1.0, sum / sqrt(norm1) / sqrt(norm2)));
}

static float
CosineSimilarity(const void *pVect1v, const void *pVect2v, const void *qty_ptr) {
    return std::max<float>(0.0, 1.0 - NormScalarProduct(pVect1v, pVect2v, qty_ptr));
}

#if defined(USE_SSE)
static float
NormScalarProductSIMD(const void *pVect1v, const void *pVect2v, const void *qty_ptr) {
    size_t qty = *((size_t *) qty_ptr);
    float *pVect1 = (float *) pVect1v;
    float *pVect2 = (float *) pVect2v;
    size_t qty16  = qty/16;
    size_t qty4  = qty/4;

    const float* pEnd1 = pVect1 + 16  * qty16;
    const float* pEnd2 = pVect1 + 4  * qty4;
    const float* pEnd3 = pVect1 + qty;

    __m128  v1, v2;
    __m128  sum_prod = _mm_set1_ps(0);
    __m128  sum_square1 = sum_prod;
    __m128  sum_square2 = sum_prod;

    while (pVect1 < pEnd1) {
        v1   = _mm_loadu_ps(pVect1); pVect1 += 4;
        v2   = _mm_loadu_ps(pVect2); pVect2 += 4;
        sum_prod  = _mm_add_ps(sum_prod, _mm_mul_ps(v1, v2));
        sum_square1  = _mm_add_ps(sum_square1, _mm_mul_ps(v1, v1));
        sum_square2  = _mm_add_ps(sum_square2, _mm_mul_ps(v2, v2));

        v1   = _mm_loadu_ps(pVect1); pVect1 += 4;
        v2   = _mm_loadu_ps(pVect2); pVect2 += 4;
        sum_prod  = _mm_add_ps(sum_prod, _mm_mul_ps(v1, v2));
        sum_square1  = _mm_add_ps(sum_square1, _mm_mul_ps(v1, v1));
        sum_square2  = _mm_add_ps(sum_square2, _mm_mul_ps(v2, v2));

        v1   = _mm_loadu_ps(pVect1); pVect1 += 4;
        v2   = _mm_loadu_ps(pVect2); pVect2 += 4;
        sum_prod  = _mm_add_ps(sum_prod, _mm_mul_ps(v1, v2));
        sum_square1  = _mm_add_ps(sum_square1, _mm_mul_ps(v1, v1));
        sum_square2  = _mm_add_ps(sum_square2, _mm_mul_ps(v2, v2));

        v1   = _mm_loadu_ps(pVect1); pVect1 += 4;
        v2   = _mm_loadu_ps(pVect2); pVect2 += 4;
        sum_prod  = _mm_add_ps(sum_prod, _mm_mul_ps(v1, v2));
        sum_square1  = _mm_add_ps(sum_square1, _mm_mul_ps(v1, v1));
        sum_square2  = _mm_add_ps(sum_square2, _mm_mul_ps(v2, v2));
    }

    while (pVect1 < pEnd2) {
        v1   = _mm_loadu_ps(pVect1); pVect1 += 4;
        v2   = _mm_loadu_ps(pVect2); pVect2 += 4;
        sum_prod  = _mm_add_ps(sum_prod, _mm_mul_ps(v1, v2));
        sum_square1  = _mm_add_ps(sum_square1, _mm_mul_ps(v1, v1));
        sum_square2  = _mm_add_ps(sum_square2, _mm_mul_ps(v2, v2));
    }

    float PORTABLE_ALIGN16 TmpResProd[4];
    float PORTABLE_ALIGN16 TmpResSquare1[4];
    float PORTABLE_ALIGN16 TmpResSquare2[4];

    _mm_store_ps(TmpResProd, sum_prod);
    float sum = TmpResProd[0] + TmpResProd[1] + TmpResProd[2] + TmpResProd[3];
    _mm_store_ps(TmpResSquare1, sum_square1);
    float norm1 = TmpResSquare1[0] + TmpResSquare1[1] + TmpResSquare1[2] + TmpResSquare1[3];
    _mm_store_ps(TmpResSquare2, sum_square2);
    float norm2 = TmpResSquare2[0] + TmpResSquare2[1] + TmpResSquare2[2] + TmpResSquare2[3];

    while (pVect1 < pEnd3) {
        sum += (*pVect1) * (*pVect2);
        norm1 += (*pVect1) * (*pVect1);
        norm2 += (*pVect2) * (*pVect2);

        ++pVect1; ++pVect2;
    }

    static const float eps = std::numeric_limits<float>::min() * 2;

    if (norm1 < eps || norm2 < eps) {
        // Issue #321, let's make computation scikitlearn-compatible,
        // We return 0 if at least one vector has nearly zero norm,
        // to be compatible with sklearn
        return 0;
    }
    /*
     * Sometimes due to rounding errors, we get values > 1 or < -1.
     * This throws off other functions that use scalar product, e.g., acos
     */
    return std::max<float>(-1.0, std::min<float>(1.0, sum / sqrt(norm1) / sqrt(norm2)));
}

static float
CosineSimilaritySIMD(const void *pVect1v, const void *pVect2v, const void *qty_ptr) {
    return std::max<float>(0.0, 1.0 - NormScalarProductSIMD(pVect1v, pVect2v, qty_ptr));
}

#endif

#if defined(USE_AVX)
static float
NormScalarProductAVX(const void *pVect1v, const void *pVect2v, const void *qty_ptr) {
    size_t qty = *((size_t *) qty_ptr);
    float *pVect1 = (float *) pVect1v;
    float *pVect2 = (float *) pVect2v;

    size_t qty16 = qty/16;
    size_t qty8 = qty/8;
    const float* pEnd1 = pVect1 + 16 * qty16;
    const float* pEnd2 = pVect1 + 8 * qty8;
    const float* pEnd3 = pVect1 + qty;

    __m256  v1, v2;
    __m256  sum_prod = _mm256_set1_ps(0);
    __m256  sum_square1 = sum_prod;
    __m256  sum_square2 = sum_prod;

    while (pVect1 < pEnd1) {
        v1   = _mm256_loadu_ps(pVect1); pVect1 += 8;
        v2   = _mm256_loadu_ps(pVect2); pVect2 += 8;
        sum_prod  = _mm256_add_ps(sum_prod, _mm256_mul_ps(v1, v2));
        sum_square1  = _mm256_add_ps(sum_square1, _mm256_mul_ps(v1, v1));
        sum_square2  = _mm256_add_ps(sum_square2, _mm256_mul_ps(v2, v2));

        v1   = _mm256_loadu_ps(pVect1); pVect1 += 8;
        v2   = _mm256_loadu_ps(pVect2); pVect2 += 8;
        sum_prod  = _mm256_add_ps(sum_prod, _mm256_mul_ps(v1, v2));
        sum_square1  = _mm256_add_ps(sum_square1, _mm256_mul_ps(v1, v1));
        sum_square2  = _mm256_add_ps(sum_square2, _mm256_mul_ps(v2, v2));
    }

    while (pVect1 < pEnd2) {
        v1   = _mm256_loadu_ps(pVect1); pVect1 += 8;
        v2   = _mm256_loadu_ps(pVect2); pVect2 += 8;
        sum_prod  = _mm256_add_ps(sum_prod, _mm256_mul_ps(v1, v2));
        sum_square1  = _mm256_add_ps(sum_square1, _mm256_mul_ps(v1, v1));
        sum_square2  = _mm256_add_ps(sum_square2, _mm256_mul_ps(v2, v2));
    }

    float PORTABLE_ALIGN32 TmpResProd[8];
    float PORTABLE_ALIGN32 TmpResSquare1[8];
    float PORTABLE_ALIGN32 TmpResSquare2[8];

    _mm256_store_ps(TmpResProd, sum_prod);
    float sum = TmpResProd[0] + TmpResProd[1] + TmpResProd[2] + TmpResProd[3] +
                TmpResProd[4] + TmpResProd[5] + TmpResProd[6] + TmpResProd[7];
    _mm256_store_ps(TmpResSquare1, sum_square1);
    float norm1 = TmpResSquare1[0] + TmpResSquare1[1] + TmpResSquare1[2] + TmpResSquare1[3] +
                  TmpResSquare1[4] + TmpResSquare1[5] + TmpResSquare1[6] + TmpResSquare1[7];
    _mm256_store_ps(TmpResSquare2, sum_square2);
    float norm2 = TmpResSquare2[0] + TmpResSquare2[1] + TmpResSquare2[2] + TmpResSquare2[3] +
                  TmpResSquare2[4] + TmpResSquare2[5] + TmpResSquare2[6] + TmpResSquare2[7];

    while (pVect1 < pEnd3) {
        sum += (*pVect1) * (*pVect2);
        norm1 += (*pVect1) * (*pVect1);
        norm2 += (*pVect2) * (*pVect2);
        ++pVect1; ++pVect2;
    }

    static const float eps = std::numeric_limits<float>::min() * 2;

    if (norm1 < eps || norm2 < eps) {
        // Issue #321, let's make computation scikitlearn-compatible,
        // We return 0 if at least one vector has nearly zero norm,
        // to be compatible with sklearn
        return 0;
    }
    /*
     * Sometimes due to rounding errors, we get values > 1 or < -1.
     * This throws off other functions that use scalar product, e.g., acos
     */
    return std::max<float>(-1.0, std::min<float>(1.0, sum / sqrt(norm1) / sqrt(norm2)));
}

static float
CosineSimilarityAVX(const void *pVect1v, const void *pVect2v, const void *qty_ptr) {
    return std::max<float>(0.0, 1.0 - NormScalarProductAVX(pVect1v, pVect2v, qty_ptr));
}

#endif

#if defined(USE_AVX512)
static float
NormScalarProductAVX512(const void *pVect1v, const void *pVect2v, const void *qty_ptr) {
    size_t qty = *((size_t *) qty_ptr);
    float *pVect1 = (float *) pVect1v;
    float *pVect2 = (float *) pVect2v;

    size_t qty16 = qty/16;
    const float* pEnd1 = pVect1 + 16 * qty16;
    const float* pEnd2 = pVect1 + qty;

    __m512  v1, v2;
    __m512  sum_prod = _mm512_set1_ps(0);
    __m512  sum_square1 = sum_prod;
    __m512  sum_square2 = sum_prod;

    while (pVect1 < pEnd1) {
        v1   = _mm512_loadu_ps(pVect1); pVect1 += 16;
        v2   = _mm512_loadu_ps(pVect2); pVect2 += 16;
        sum_prod  = _mm512_add_ps(sum_prod, _mm512_mul_ps(v1, v2));
        sum_square1  = _mm512_add_ps(sum_square1, _mm512_mul_ps(v1, v1));
        sum_square2  = _mm512_add_ps(sum_square2, _mm512_mul_ps(v2, v2));
    }

    float PORTABLE_ALIGN64 TmpResProd[16];
    float PORTABLE_ALIGN64 TmpResSquare1[16];
    float PORTABLE_ALIGN64 TmpResSquare2[16];

    _mm512_store_ps(TmpResProd, sum_prod);
    float sum = TmpResProd[0] + TmpResProd[1] + TmpResProd[2] + TmpResProd[3] +
                TmpResProd[4] + TmpResProd[5] + TmpResProd[6] + TmpResProd[7] +
                TmpResProd[8] + TmpResProd[9] + TmpResProd[10] + TmpResProd[11] +
                TmpResProd[12] + TmpResProd[13] + TmpResProd[14] + TmpResProd[15];
    _mm512_store_ps(TmpResSquare1, sum_square1);
    float norm1 = TmpResSquare1[0] + TmpResSquare1[1] + TmpResSquare1[2] + TmpResSquare1[3] +
                  TmpResSquare1[4] + TmpResSquare1[5] + TmpResSquare1[6] + TmpResSquare1[7] +
                  TmpResSquare1[8] + TmpResSquare1[9] + TmpResSquare1[10] + TmpResSquare1[11] +
                  TmpResSquare1[12] + TmpResSquare1[13] + TmpResSquare1[14] + TmpResSquare1[15];
    _mm512_store_ps(TmpResSquare2, sum_square2);
    float norm2 = TmpResSquare2[0] + TmpResSquare2[1] + TmpResSquare2[2] + TmpResSquare2[3] +
                  TmpResSquare2[4] + TmpResSquare2[5] + TmpResSquare2[6] + TmpResSquare2[7] +
                  TmpResSquare2[8] + TmpResSquare2[9] + TmpResSquare2[10] + TmpResSquare2[11] +
                  TmpResSquare2[12] + TmpResSquare2[13] + TmpResSquare2[14] + TmpResSquare2[15];

    while (pVect1 < pEnd2) {
        sum += (*pVect1) * (*pVect2);
        norm1 += (*pVect1) * (*pVect1);
        norm2 += (*pVect2) * (*pVect2);
        ++pVect1; ++pVect2;
    }

    static const float eps = std::numeric_limits<float>::min() * 2;

    if (norm1 < eps || norm2 < eps) {
        // Issue #321, let's make computation scikitlearn-compatible,
        // We return 0 if at least one vector has nearly zero norm,
        // to be compatible with sklearn
        return 0;
    }
    /*
     * Sometimes due to rounding errors, we get values > 1 or < -1.
     * This throws off other functions that use scalar product, e.g., acos
     */
    return std::max<float>(-1.0, std::min<float>(1.0, sum / sqrt(norm1) / sqrt(norm2)));
}

static float
CosineSimilarityAVX512(const void *pVect1v, const void *pVect2v, const void *qty_ptr) {
    return std::max<float>(0.0, 1.0 - NormScalarProductAVX512(pVect1v, pVect2v, qty_ptr));
}

#endif

#if defined(USE_SSE)
static DISTFUNC<float> CosineSimilarityFunc = CosineSimilaritySIMD;
#else
static DISTFUNC<float> CosineSimilarityFunc = CosineSimilarity;
#endif

class CosineSpace : public SpaceInterface<float> {
    DISTFUNC<float> fstdistfunc_;
    size_t data_size_;
    size_t dim_;

 public:
    CosineSpace(size_t dim) {
        fstdistfunc_ = CosineSimilarityFunc;
        if (dim > 16) {
            #if defined(USE_AVX512)
            if (AVX512Capable())
                fstdistfunc_ = CosineSimilarityAVX512;
            else if (AVXCapable())
                fstdistfunc_ = CosineSimilarityAVX;
            #elif defined(USE_AVX)
            if (AVXCapable())
                fstdistfunc_ = CosineSimilarityAVX;
            #endif
        }
        dim_ = dim;
        data_size_ = dim * sizeof(float);
    }

    size_t get_data_size() {
        return data_size_;
    }

    DISTFUNC<float> get_dist_func() {
        return fstdistfunc_;
    }

    void *get_dist_func_param() {
        return &dim_;
    }

    float normalize(float dist) {
        return (2.0 - dist) / 2.0;
    }

    SpaceInterface* copy() {
        return new CosineSpace(dim_);
    }

    ~CosineSpace() {}
};

}  // namespace hnswlib
