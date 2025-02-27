(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

test_score(db, "HNSW", 128, "cosine", ["SQ8", "PQ8"], false)
test_score(db, "HNSW", 128, "euclidean", ["SQ8", "PQ8"], false)
test_score(db, "HNSW", 128, "dotProduct", ["SQ8", "PQ8"], true)

test_score(db, "IVF", 128, "cosine", ["SQ8", "PQ8"], false)
test_score(db, "IVF", 128, "euclidean", ["SQ8", "PQ8"], false)
test_score(db, "IVF", 128, "dotProduct", ["SQ8", "PQ8"], true)

}());