"""Check the public handoff using the standard library. No network access."""
import json
import re
from pathlib import Path
from urllib.parse import unquote

ROOT = Path(__file__).resolve().parents[1]


def check(root):
    def read(name):
        return (root / name).read_text(encoding="utf-8-sig")

    version = re.search(r'BuildVersion\s*=\s*"(V\d+)"', read("drift-school/launcher/Version.cs"))[1]
    state = json.loads(read("PROJECT_STATE.json"))
    guide = version + ".md"
    problems = []

    def require(ok, message):
        if not ok:
            problems.append(message)

    require(read(guide).startswith("# " + version + " "), "Wrong version guide heading")
    require("](" + guide + ")" in read("README.md"), "Link the current guide from README")
    require("| " + version + " |" in read("CHANGELOG.md"), "Add current changelog row")
    require(state["current_step"]["title"].startswith(version + " "), "Update project state")
    require("test/" + version.lower() + "-" in read(".github/workflows/windows-build.yml"),
            "Check Windows workflow branch")
    release = state.get("release")
    if release:
        require(release.get("version") == version, "Mismatched release version")
        require(re.fullmatch(r"windows-test-\d+-\d+", release["tag"]), "Invalid release tag")
        require(re.fullmatch(r"[0-9a-f]{40}", release["source_sha"]), "Invalid source SHA")
        require(re.fullmatch(r"[0-9a-f]{64}", release["sha256"]), "Invalid ZIP digest")
        require(release["url"].endswith("/" + release["tag"]), "Mismatched release URL")
        require(release["filename"] == "Drift-School-" + version + "-Windows.zip", "Wrong ZIP name")
        for field in ("source_sha", "tag", "sha256", "filename"):
            require(release[field] in read(guide), "Check guide field " + field)
        require(release["tag"] in read("README.md"), "README links to a different release")
    else:
        require(state["current_step"]["status"] == "source_snapshot", "Missing release verification")

    for path in sorted(root.glob("*.md")):
        for link in re.findall(r"\]\(([^)]+)\)", read(path.name)):
            if link.startswith(("https://", "http://", "mailto:", "#")):
                continue
            target = (root / unquote(link.split("#")[0])).resolve()
            require(root.resolve() in target.parents and target.exists(),
                    f"{path.name} missing local target {link}")
    if problems:
        raise SystemExit("\n".join(problems))
    print(f"{version} handbook checks passed. Verify public URLs and release digests separately.")


if __name__ == "__main__":
    check(ROOT)
