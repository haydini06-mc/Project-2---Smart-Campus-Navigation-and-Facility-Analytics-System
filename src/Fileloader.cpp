
// Loads facilities.txt:
// FacilityID|FacilityName|BuildingName|Category
// Rejects incorrect field counts, invalid IDs, empty fields,
// and duplicate facility IDs.

LoadResult loadFacilities(
    const std::string& filename,
    FacilityDatabase& database,
    CampusGraph& graph
) {
    LoadResult result = { 0, 0 };

    std::ifstream in;

    if (!openDataFile(filename, in)) {
        printLoadSummary(filename, result);
        return result;
    }

    std::string line;
    int lineNumber = 0;

    while (std::getline(in, line)) {
        lineNumber++;

        // Skip blank lines and comments.
        if (isCommentOrBlank(line)) {
            continue;
        }

        std::vector<std::string> fields = split(line, '|');

        std::string error;

        // Exactly four fields are required.
        if (fields.size() != 4) {
            error = "wrong field count (expected 4, found " +
                std::to_string(fields.size()) + ")";
        }
        else {
            Facility facility;

            facility.id = trim(fields[0]);
            facility.name = trim(fields[1]);
            facility.building = trim(fields[2]);
            facility.category = trim(fields[3]);

            // Add facility to database.
            if (database.addFacility(facility, error)) {
                result.accepted++;
                continue;
            }
        }

        result.rejected++;
        printWarning(filename, lineNumber, error);
    }

    printLoadSummary(filename, result);

    return result;
}

