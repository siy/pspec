#!/bin/sh
# Builds one executable that needs no Java, and tries it: build/native.sh <file name>
# Needs Maven and GraalVM for Java 25 (native-image on the path).
set -eu
cd "$(dirname "$0")/.."
name=$1

mvn -B -q -DskipTests package dependency:copy-dependencies -DincludeScope=runtime -DoutputDirectory=target/lib
cp pspec-cli/target/pspec-cli-*.jar pspec-cli/target/lib/
mkdir -p target/native
# On Windows it is a .cmd file, which this shell does not find by name.
native_image=native-image
if [ -f "${JAVA_HOME:-}/bin/native-image.cmd" ]; then native_image=$JAVA_HOME/bin/native-image.cmd; fi
# The arguments are in a file because the Windows shell would expand the `*`.
cat > target/native/arguments <<END
--no-fallback
-Os
-cp
pspec-cli/target/lib/*
-o
target/native/${name%.exe}
org.pragmatica.pspec.cli.Main
END
"$native_image" @target/native/arguments

pspec=target/native/$name
corpus=language/corpus
"$pspec" version
"$pspec" check $corpus/buy-ticket.ps.md
"$pspec" tree $corpus/buy-ticket.ps.md | tr -d '\r' | cmp - $corpus/buy-ticket.tree
"$pspec" model $corpus/rent-bike.ps.md | tr -d '\r' | cmp - $corpus/rent-bike.json
if "$pspec" check $corpus/unknown-key.refuse.ps.md 2>/dev/null; then echo "a wrong file was accepted"; exit 1; fi
echo "target/native/$name works"
