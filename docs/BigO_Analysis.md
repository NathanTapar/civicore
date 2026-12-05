# Big-O analysis

Let `n` be the number of used records in the selected array, `r` the Road count, `N` the sum of all five record counts, and `d` the district count. Each record array has capacity 100 and `d` is fixed at 4 in this program. The analysis below describes how the algorithms scale if those limits were increased; the fixed limits bound actual work.

Text fields have a maximum of 80 bytes, so record comparisons, copies and formatted field output are treated as bounded work. If the text limit were allowed to grow to `L`, string operations would introduce an additional factor of up to `L`. Auxiliary space excludes the application's existing `CityData` arrays.

## Record operations

| Operation | Best time | Worst time | Auxiliary space | Reason |
| --- | --- | --- | --- | --- |
| Check empty/full array | O(1) | O(1) | O(1) | Compare the stored count with zero or 100 |
| Linear ID search | O(1) | O(n) | O(1) | First element can match; otherwise inspect up to all used elements |
| Add record | O(1) | O(n) | O(1) | Duplicate detection scans existing IDs; insertion at `array[count]` is O(1) |
| View all records | O(n) | O(n) | O(1) | Traverse and display every used record |
| Update record | O(1) | O(n) | O(1) | Linear search dominates; collecting/assigning one replacement is bounded work |
| Delete record | O(n) | O(n) | O(1) | Search for the ID and shift later elements left; combined work is linear |
| Update request status | O(1) | O(n) | O(1) | Linear search followed by one validated field assignment |

Deletion remains O(n) even when deleting the first or final record: the first case requires shifting almost all records, while the final case requires searching almost all records. Empty input arrays return in O(1). Clearing the vacated final element and changing the count each take O(1).

Required input can be retried until valid, so elapsed interactive time also depends on how many invalid lines the user enters. Those retries are separate from the record-count costs above.

## Road search and sort

| Algorithm or menu action | Best time | Worst time | Auxiliary space |
| --- | --- | --- | --- |
| Manual linear search | O(1) | O(r) | O(1) |
| Binary-search kernel on ID-sorted roads | O(1) | O(log r) | O(1) |
| Stable Bubble Sort by ID, name or traffic | O(r) | O(r²) | O(1) |
| Binary-search menu action, including preparation | O(r) | O(r²) | O(r) |

Binary search halves the remaining interval each iteration, so its kernel has logarithmic worst-case time. It requires roads sorted by ID. The menu action first copies `r` active records in O(r), then sorts that copy with Bubble Sort, then performs the O(log r) search. Its total worst-case time is therefore **O(r²)**, and its best case for an already ID-sorted input copy is O(r). Quoting only O(log r) for the complete menu action would omit its preparation cost.

The temporary binary-search array is declared with the fixed capacity `MAX_RECORDS`, so it always reserves room for 100 Road objects in this implementation. It is O(MAX_RECORDS) storage; when capacity grows with the input size, this is described as O(r) auxiliary space. The source Road array is not reordered by this search.

Bubble Sort makes up to `r - 1` passes. Its inner loop shrinks after each pass, producing at most `r(r - 1) / 2` adjacent comparisons, which is O(r²). An early-exit flag stops after one pass if no swap occurs, giving O(r) best-case time. A temporary Road record is the only extra record storage for the in-place sort.

Only greater keys are swapped, so equal values retain their relative order. ID sorting is numeric ascending, name sorting is case-sensitive string ascending, and traffic sorting follows Low, Moderate, High. Stability does not change the time complexity.

## Statistics, matrix and dynamic memory

| Operation | Time | Auxiliary space | Reason |
| --- | --- | --- | --- |
| Calculate city statistics | O(N) | O(1) | Traverse the five used arrays once |
| Print calculated totals | O(1) | O(1) | Fixed number of statistics |
| Display district matrix | O(d²) | O(1) | Visit every matrix cell |
| Count one district's connections | O(d) | O(1) | Scan one row |
| Count all districts and unique links | O(d²) | O(1) | Scan each row and the upper triangle |
| Set one undirected connection | O(1) | O(1) | Assign two symmetric cells after validation |
| Dynamic traffic memory report | O(r) | O(r) | Allocate, fill and traverse `r` traffic scores, then release them |

Matrix storage itself is O(d²). With the current four districts, all matrix operations have a small constant upper bound; O(d²) explains the nested traversal if the network is expanded. The initial matrix and edits are independent of Road records, so district network costs do not depend on `r`.

The dynamic traffic report has two linear traversals: one copies traffic levels into the allocated integer array, and one processes them through pointers. Their sum is O(r). It displays addresses, uses pointer arithmetic and dereferencing, pairs `new[]` with `delete[]`, and resets the pointer to `nullptr`. If there are no roads, it returns in O(1) without allocation.

## Overall storage and tradeoff

Persistent session storage consists of five fixed arrays of at most 100 records, their counts, and a 4 × 4 integer matrix. In terms of variable capacities, storage is O(total record capacity + d²); with the configured limits, it is bounded. `std::string` fields manage their own text storage within the validated text limit.

Fixed arrays make traversal, shifting, indices, and capacity checks visible for learning. Their main costs are linear ID lookups and shifting on deletion. Bubble Sort is simple to inspect but quadratic in the worst case. The binary-search demonstration shows a logarithmic kernel while making its real sorting and copy costs explicit. These choices fit the 100-record educational scope.
