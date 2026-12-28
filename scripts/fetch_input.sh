#!/usr/bin/env bash
set -euo pipefail

YEAR=2026
MAX_DAY=12
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
ENV_FILE="${ROOT_DIR}/.env"

usage() {
    echo "Usage: $0 <day 1-${MAX_DAY}> [--force]" >&2
    exit 1
}

force=0
raw_day=""
for arg in "$@"; do
    case "$arg" in
    --force | -f) force=1 ;;
    -h | --help) usage ;;
    *)
        if [[ -z "$raw_day" ]]; then
            raw_day="$arg"
        else
            usage
        fi
        ;;
    esac
done

[[ -n "$raw_day" && "$raw_day" =~ ^[0-9]+$ ]] || usage

day_num=$((10#$raw_day))
if ((day_num < 1 || day_num > MAX_DAY)); then
    echo "Error: day must be between 1 and ${MAX_DAY} (got: $raw_day)" >&2
    exit 1
fi

printf -v day_pad '%02d' "$day_num"
out_dir="${ROOT_DIR}/days/day${day_pad}"
out_file="${out_dir}/input.txt"

if ((force == 0)) && [[ -s "$out_file" ]]; then
    exit 0
fi

load_env_file() {
    local file="$1"
    [[ -f "$file" ]] || return 0
    while IFS= read -r line || [[ -n "$line" ]]; do
        line="${line%$'\r'}"
        [[ -z "$line" || "$line" =~ ^[[:space:]]*# ]] && continue
        [[ "$line" == *=* ]] || continue
        local key="${line%%=*}"
        local val="${line#*=}"
        key="${key#"${key%%[![:space:]]*}"}"
        key="${key%"${key##*[![:space:]]}"}"
        val="${val#"${val%%[![:space:]]*}"}"
        val="${val%"${val##*[![:space:]]}"}"
        if [[ "$val" =~ ^\"(.*)\"$ ]]; then
            val="${BASH_REMATCH[1]}"
        elif [[ "$val" =~ ^\'(.*)\'$ ]]; then
            val="${BASH_REMATCH[1]}"
        fi
        case "$key" in
        AOC_SESSION) [[ -z "${AOC_SESSION:-}" ]] && AOC_SESSION="$val" ;;
        AOC_USER_AGENT) [[ -z "${AOC_USER_AGENT:-}" ]] && AOC_USER_AGENT="$val" ;;
        esac
    done <"$file"
}

load_env_file "$ENV_FILE"

if [[ -z "${AOC_SESSION:-}" || "$AOC_SESSION" == "your_session_cookie_here" ]]; then
    echo "Error: AOC_SESSION is not configured." >&2
    echo "Copy .env.example to .env and set AOC_SESSION to your adventofcode.com session cookie." >&2
    exit 1
fi

if [[ "$AOC_SESSION" =~ [[:space:]\"\'] ]]; then
    echo "Error: AOC_SESSION contains invalid whitespace or quote characters." >&2
    exit 1
fi

user_agent="${AOC_USER_AGENT:-advent-of-code-${YEAR}-c-client}"
url="https://adventofcode.com/${YEAR}/day/${day_num}/input"

mkdir -p "$out_dir"
tmp_file="$(mktemp "${out_dir}/.input.XXXXXX")"
trap 'rm -f "$tmp_file"' EXIT

http_code="$(
    printf 'cookie = "session=%s"\n' "$AOC_SESSION" |
        curl -sS -K - \
            -H "User-Agent: ${user_agent}" \
            -w '%{http_code}' \
            -o "$tmp_file" \
            "$url"
)"

if [[ "$http_code" != "200" ]]; then
    echo "Error: failed to fetch ${url} (HTTP ${http_code})" >&2
    if [[ -s "$tmp_file" ]]; then
        head -n 3 "$tmp_file" >&2
    fi
    exit 1
fi

mv "$tmp_file" "$out_file"
echo "Downloaded days/day${day_pad}/input.txt"
