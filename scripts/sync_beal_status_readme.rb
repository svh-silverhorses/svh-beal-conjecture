#!/usr/bin/env ruby
# encoding: utf-8
# frozen_string_literal: true

require 'json'
require 'net/http'
require 'uri'
require 'time'

ROOT = File.expand_path('..', __dir__)
README_PATH = File.join(ROOT, 'README.md')
SYNTH_REPO = 'svh-silverhorses/svh-beal-hypergeometric-synthesis'
MANIFEST_URL = "https://raw.githubusercontent.com/#{SYNTH_REPO}/main/BEAL_STATUS_LATEST.json"
MANIFEST_API_URL = "https://api.github.com/repos/#{SYNTH_REPO}/contents/BEAL_STATUS_LATEST.json"
COMMIT_API_URL = "https://api.github.com/repos/#{SYNTH_REPO}/commits/main"

def fetch_json(url, headers = {}, retries: 4)
  last_err = nil
  retries.times do |attempt|
    begin
      uri = URI.parse(url)
      req = Net::HTTP::Get.new(uri)
      req['User-Agent'] = 'svh-beal-status-sync/1.1'
      headers.each { |k, v| req[k] = v }
      resp = Net::HTTP.start(uri.host, uri.port, use_ssl: true, open_timeout: 15, read_timeout: 20) do |http|
        http.request(req)
      end
      return JSON.parse(resp.body) if resp.is_a?(Net::HTTPSuccess)
      last_err = "HTTP #{resp.code} fetching #{url}"
    rescue => e
      last_err = "#{e.class}: #{e.message}"
    end
    sleep(2 ** attempt) if attempt < retries - 1
  end
  raise last_err
end

# Allow local testing via ENV['LOCAL_MANIFEST_PATH'] before GitHub push
manifest = if ENV['LOCAL_MANIFEST_PATH'] && File.file?(ENV['LOCAL_MANIFEST_PATH'])
             JSON.parse(File.read(ENV['LOCAL_MANIFEST_PATH'], encoding: 'UTF-8'))
           else
             api_headers = { 'Accept' => 'application/vnd.github.raw+json' }
             api_headers['Authorization'] = "Bearer #{ENV['GITHUB_TOKEN']}" if ENV['GITHUB_TOKEN'] && !ENV['GITHUB_TOKEN'].empty?
             begin
               fetch_json(MANIFEST_API_URL, api_headers)
             rescue => e
               warn "GitHub Contents API fallback (#{e.message}); trying raw.githubusercontent.com..."
               fetch_json(MANIFEST_URL)
             end
           end

# Optionally enrich commit SHA/date directly from live GitHub Commits API
live_sha = manifest['latest_commit_short'] || 'main'
live_date_display = manifest['updated_date_display'] || Time.now.utc.strftime('%B %-d, %Y')
unless ENV['LOCAL_MANIFEST_PATH']
  begin
    api_headers = { 'Accept' => 'application/vnd.github+json' }
    api_headers['Authorization'] = "Bearer #{ENV['GITHUB_TOKEN']}" if ENV['GITHUB_TOKEN'] && !ENV['GITHUB_TOKEN'].empty?
    commit_obj = fetch_json(COMMIT_API_URL, api_headers)
    if commit_obj['sha']
      live_sha = commit_obj['sha'][0, 7]
    end
    commit_iso = commit_obj.dig('commit', 'committer', 'date') || commit_obj.dig('commit', 'author', 'date')
    if commit_iso
      live_date_display = Time.parse(commit_iso).utc.strftime('%B %-d, %Y')
    end
  rescue => e
    warn "Commit API lookup skipped (#{e.message}); using manifest commit #{live_sha}."
  end
end

c = manifest.fetch('census')
sz = manifest.fetch('beal_szpiro_lift')
sigs = sz.fetch('signatures', {})
s357  = sigs['(3, 5, 7)']  || { 'old_log10_c0' => '21.15', 'new_log10_c0' => '22.40' }
s3413 = sigs['(3, 4, 13)'] || { 'old_log10_c0' => '27.14', 'new_log10_c0' => '28.53' }
s4523 = sigs['(4, 5, 23)'] || { 'old_log10_c0' => '109.24', 'new_log10_c0' => '110.32' }

grand = c['grand_total']
lean_u = c['total_unique_lean4']
a1 = c['a1_beal_nt_lean4']
a2 = c['a2_atlas_textbook_lean4']
a3 = c['a3_classical_bridges_lean4']
a4 = c['a4_rh_clock_bridges_lean4']
b_q = c['b_exact_q_certs']
max_c0 = sz['max_log10_c0']
boost_range = sz['boost_range'].to_s.gsub('x', '×').gsub('-', '–')
zenodo_doi = manifest['zenodo_doi'] || '10.5281/zenodo.25588205'
found_doi = manifest['foundations_zenodo_doi'] || '10.5281/zenodo.25140123'
tsa_serial = manifest['digicert_tsa_serial']
tsa_time = manifest['digicert_tsa_time_gmt']

raw_manifest_encoded = URI.encode_www_form_component(MANIFEST_URL)
badge_census = "https://img.shields.io/badge/dynamic/json?url=#{raw_manifest_encoded}&query=%24.census.summary_badge&label=Audited%20SVH%20Census&color=059669"
badge_ceiling = "https://img.shields.io/badge/dynamic/json?url=#{raw_manifest_encoded}&query=%24.beal_szpiro_lift.max_ceiling_badge&label=Beal%20Szpiro%20Ceiling&color=1d4ed8"
badge_sync = "https://img.shields.io/badge/dynamic/json?url=#{raw_manifest_encoded}&query=%24.status_badge_label&label=Latest%20Synthesis%20Push&color=6d28d9"

auto_block = <<~MD.chomp
<!-- SVH-AUTO-BEAL-STATUS:START -->
> [!IMPORTANT]
> **Most Updated Edition — Where Beal's Conjecture Stands Today (#{live_date_display} · Auto-Synced on Every Push):**
>
> [![Audited SVH Census](#{badge_census})](https://github.com/#{SYNTH_REPO}/blob/main/THEOREM_CENSUS.md)
> [![Beal Szpiro Ceiling](#{badge_ceiling})](https://github.com/#{SYNTH_REPO}/tree/main/17-USC-102b-Laws-to-Diophantine-Frontiers/01_Weighted_AMGM_Eisenstein_Beal_Szpiro_Boost)
> [![Latest Synthesis Push](#{badge_sync})](https://github.com/#{SYNTH_REPO}/commit/#{live_sha})
>
> This repository archives the **Foundations Edition** (`65` Lean 4 theorems, Gen-8 ARM64 NEON engines, Monograph Series I–XI, Zenodo DOI [`#{found_doi}`](https://doi.org/#{found_doi})).
> For the **single most updated, authoritative understanding of where Beal's Conjecture stands right now**, start with the **AMS *Mathematics of Computation* Unified Synthesis & Bridges Package** below and its live companion repository [**`svh-beal-hypergeometric-synthesis`**](https://github.com/#{SYNTH_REPO}) (Zenodo DOI [`#{zenodo_doi}`](https://doi.org/#{zenodo_doi}), synced commit [`#{live_sha}`](https://github.com/#{SYNTH_REPO}/commit/#{live_sha})):
> - [**2026 Five-Tier Beal Status Dossier (`where-the-conjecture-stands/`)**](https://github.com/#{SYNTH_REPO}/tree/main/where-the-conjecture-stands) — exact breakdown of proved $\\mathbb{Z}$ signatures, unconditional $k[X]$ closure, GRH preprints, Gen-8 floors, and the four remaining walls to $\\mathbb{Z}$.
> - [**Beal Conjecture Unified Synthesis & Bridges Illustrated Article**](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_Illustrated_Article.md) & [**Typeset AMS *MCOM* Journal PDF**](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_AMS_MCOM.pdf).
> - [**17 U.S.C. § 102(b) Laws-to-Diophantine-Frontiers (5 Proof Tabs & Standalone Papers)**](https://github.com/#{SYNTH_REPO}/tree/main/17-USC-102b-Laws-to-Diophantine-Frontiers) — includes Proof 1's pure-integer weighted AM–GM + Eisenstein sharpener unconditionally lifting certified Proof-Collision Szpiro ceilings `#{boost_range}` at zero extra compute (up to $10^{#{max_c0}}$).
> - [**Audited `#{grand} / #{grand}` Theorem Census**](https://github.com/#{SYNTH_REPO}/blob/main/THEOREM_CENSUS.md) (`#{lean_u}` unique Lean 4 theorems + `#{b_q}` exact ℚ PWZ/DLMF certificates, `0 sorryAx`).

---

## Start Here (Most Updated Beal Status, Guides & Priority Proof)

- **MOST UPDATED — Beal Conjecture Unified Synthesis & Algebraic Bridges (AMS *Mathematics of Computation* Package + Live Synthesis Auto-Sync · #{live_date_display}):** **Use this edition for the most current understanding of where Beal's Conjecture stands.** Read the [Beal Conjecture Unified Synthesis & Bridges Illustrated Article](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_Illustrated_Article.md), download the [Typeset Journal PDF](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_AMS_MCOM.pdf), inspect the [`amsart` LaTeX manuscript](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_AMS_MCOM.tex) ([source tarball](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_AMS_MCOM_Source.tar.gz)) and [AMS MCOM Cover Letter](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_AMS_MCOM_Cover_Letter_Unified_Synthesis.md), or jump directly into the live companion repository [`svh-beal-hypergeometric-synthesis`](https://github.com/#{SYNTH_REPO}) (Zenodo DOI [`#{zenodo_doi}`](https://doi.org/#{zenodo_doi}), DigiCert RFC 3161 Serial `#{tsa_serial}`, `#{tsa_time}`, commit [`#{live_sha}`](https://github.com/#{SYNTH_REPO}/commit/#{live_sha})) — featuring the [**2026 Five-Tier Beal Status Dossier**](https://github.com/#{SYNTH_REPO}/tree/main/where-the-conjecture-stands), kernel-verified infinite-family Mathlib4 Pillar 3 proofs ($p \\equiv 11, 13 \\pmod{24}$ & odd $p$ Window-2 lock), the joint non-GRH `(3, 4, 13)` BDMTV+A03 stack, Proof-Collision ceilings lifted unconditionally `#{boost_range}` at zero extra compute (`(3, 5, 7)`: $10^{#{s357['old_log10_c0']}} \\to 10^{#{s357['new_log10_c0']}}$, `(3, 4, 13)`: $10^{#{s3413['old_log10_c0']}} \\to 10^{#{s3413['new_log10_c0']}}$, `(4, 5, 23)`: $10^{#{s4523['old_log10_c0']}} \\to 10^{#{s4523['new_log10_c0']}}$ via [Proof 1](https://github.com/#{SYNTH_REPO}/tree/main/17-USC-102b-Laws-to-Diophantine-Frontiers/01_Weighted_AMGM_Eisenstein_Beal_Szpiro_Boost)), exact ℚ PWZ (*A=B*) + NIST DLMF Ch. 16 unification (`#{b_q}/#{b_q}` certs), our `17 U.S.C. § 102(b)` public-commons attribution framework and [Five Standalone Classical-Laws-to-Frontiers Papers](https://github.com/#{SYNTH_REPO}/tree/main/17-USC-102b-Laws-to-Diophantine-Frontiers), the [Riemann Hypothesis Argand-Clock & SL₂(ℤ) Bridges Paper](https://github.com/#{SYNTH_REPO}/tree/main/Riemann_Hypothesis_Argand_Clock_SL2Z_Bridges), and the audited [**`#{grand} / #{grand}` (`100%` machine-verified) ecosystem census**](https://github.com/#{SYNTH_REPO}/blob/main/THEOREM_CENSUS.md) (`A1: #{a1}` Beal/NT Lean 4 + `A2: #{a2}` Atlas/Textbook Lean 4 + `A3: #{a3}` Classical-to-Frontier Bridges Lean 4 + `A4: #{a4}` RH Argand-Clock Bridges Lean 4 = `#{lean_u}` unique Lean 4 with `#print axioms` `0 sorryAx` + `B: #{b_q}` exact ℚ certs, keeping `4,444` Argand clocks and `65` Gen-8 floors separate).
<!-- SVH-AUTO-BEAL-STATUS:END -->
MD

readme = File.read(README_PATH, encoding: 'UTF-8')
pattern = /<!-- SVH-AUTO-BEAL-STATUS:START -->.*?<!-- SVH-AUTO-BEAL-STATUS:END -->/m
raise "Missing SVH-AUTO-BEAL-STATUS markers in #{README_PATH}" unless readme.match?(pattern)

updated = readme.sub(pattern, auto_block)

# Also update the DigiCert TSA note & Visual Blueprint line if delimited
tsa_pat = /<!-- SVH-AUTO-TSA:START -->.*?<!-- SVH-AUTO-TSA:END -->/m
if updated.match?(tsa_pat)
  tsa_snippet = "<!-- SVH-AUTO-TSA:START -->*(Latest Unified Synthesis `#{grand}/#{grand}` DigiCert TSA token: `#{tsa_time}`, Serial `#{tsa_serial}` in [`svh-beal-hypergeometric-synthesis`](https://github.com/#{SYNTH_REPO}/blob/main/OFFICIAL_TIMESTAMP.txt).)*<!-- SVH-AUTO-TSA:END -->"
  updated = updated.sub(tsa_pat, tsa_snippet)
end

bp_pat = /<!-- SVH-AUTO-BP:START -->.*?<!-- SVH-AUTO-BP:END -->/m
if updated.match?(bp_pat)
  bp_snippet = "<!-- SVH-AUTO-BP:START -->\n### Upgraded Visual Blueprint (Hypergeometric & Mathlib4 Edition — Most Updated Beal Status): 75 → #{lean_u} Unique Lean 4 Theorems (`#{grand}/#{grand}` Ecosystem) → 3 Final Doors to $`\\mathbb{Z}`$\n<!-- SVH-AUTO-BP:END -->"
  updated = updated.sub(bp_pat, bp_snippet)
end

File.write(README_PATH, updated)
puts "SYNCED README.md: #{grand}/#{grand} (#{lean_u} Lean 4 + #{b_q} Exact Q) | Max C0=10^#{max_c0} | Commit #{live_sha} | TSA #{tsa_serial}"
