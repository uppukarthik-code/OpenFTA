/*
 * fta_cli.c - minimal headless driver for the OpenFTA analysis engine.
 *
 * Loads a .fta tree (and its .ped primary events database), then runs
 * the same engine routines the Swing GUI invokes through JNI:
 *   - mcs_algebraic()      : minimal cut sets (algebraic method)
 *   - calculate_probs()    : quantitative top-event probability
 *   - generate_monte_carlo_simulation() : optional Monte Carlo
 *
 * Usage: fta_cli <tree.fta> [max_order] [monte_carlo_runs] [seed]
 *
 * All output is deterministic: cut sets and probabilities are exact
 * calculations, and the Monte Carlo simulation uses rand() without the
 * engine ever calling srand(), which C defines as equivalent to
 * srand(1).  Identical inputs therefore produce identical reports on
 * every run (only the embedded timestamp lines differ).  Pass an
 * explicit seed as the fourth argument to vary the Monte Carlo
 * sampling deliberately.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boolean.h"
#include "fta.h"
#include "StringUtilities.h"
#include "treeP.h"
#include "treeUtil.h"
#include "util.h"
#include "FileUtilities.h"
#include "PED_shell.h"
#include "CutSetsByAlgebraicMethod.h"
#include "CutSetsCommon.h"
#include "ProbabilityAnalysis.h"
#include "MonteCarloSimulation.h"

TREE tree;

static void cat_file(const char *path)
{
    FILE *f = fopen(path, "r");
    int c;
    if (!f) {
        printf("(report file %s not found)\n", path);
        return;
    }
    while ((c = getc(f)) != EOF) putchar(c);
    fclose(f);
}

int main(int argc, char **argv)
{
    char *fname;
    char *tree_filename;
    char *mcs_report, *probs_report, *monte_report;
    int   order = 100;
    int   monte_runs = 0;
    int   err;

    if (argc < 2) {
        fprintf(stderr,
            "usage: %s <tree.fta> [max_order] [monte_carlo_runs] [seed]\n",
            argv[0]);
        return 2;
    }
    fname = argv[1];
    if (argc > 2) order = atoi(argv[2]);
    if (argc > 3) monte_runs = atoi(argv[3]);
    if (argc > 4) srand((unsigned)atoi(argv[4]));

    tree_new(&tree);

    err = load_tree(&tree, fname);
    if (err != TREE_OK) {
        fprintf(stderr, "ERROR: failed to load tree '%s' (code %d)\n",
                fname, err);
        return 1;
    }

    tree.name = filename_from_pathname(fname);
    tree.path = path_from_pathname(fname);

    printf("Loaded tree : %s\n", fname);
    printf("Database    : %s\n", tree.database ? tree.database : "(none)");

    if (tree.database) {
        ped_shell_create();
        if (!ped_shell_open(tree.database)) {
            fprintf(stderr, "ERROR: failed to open database '%s'\n",
                    tree.database);
            return 1;
        }
        update_prim_events_tree(&tree);
    }

    tree_filename = SU_Join(tree.path, tree.name);

    /* ---- minimal cut sets ---- */
    mcs_report = (char *)generate_filename(tree_filename, MCS_REPORT_SUFFIX);
    if (!mcs_algebraic(mcs_report, &tree, order)) {
        fprintf(stderr, "ERROR: minimal cut set generation failed\n");
        return 1;
    }
    printf("\n================ MINIMAL CUT SETS REPORT ================\n");
    cat_file(mcs_report);

    /* reload mcs expression the way the GUI dialogs do */
    {
        char  *mcs_file = NULL;
        int    num_mcs, max_order;
        time_t date;
        Expr   e;

        file_get_mcs(tree_filename, &mcs_file, &num_mcs, &max_order,
                     &date, &e);
        if (mcs_file != NULL) {
            tree.mcs_exists = TRUE;
            tree.mcs_expr = e;
            tree.max_order = max_order;
            strfree(mcs_file);
        }
    }

    /* ---- probability analysis ---- */
    probs_report = (char *)generate_filename(tree_filename,
                                             PROBS_REPORT_SUFFIX);
    if (calculate_probs(probs_report, &tree, order, 100, 1.0f)) {
        printf("\n================ PROBABILITY REPORT =====================\n");
        cat_file(probs_report);
    } else {
        fprintf(stderr, "WARNING: probability analysis failed\n");
    }

    /* ---- optional Monte Carlo ---- */
    if (monte_runs > 0) {
        monte_report = (char *)generate_filename(tree_filename,
                                                 MONTE_CARLO_REPORT_SUFFIX);
        if (generate_monte_carlo_simulation(FALSE, NULL, monte_report,
                                            &tree, monte_runs, 1.0f)) {
            printf("\n================ MONTE CARLO REPORT =====================\n");
            cat_file(monte_report);
        } else {
            fprintf(stderr, "WARNING: Monte Carlo simulation failed\n");
        }
    }

    return 0;
}
