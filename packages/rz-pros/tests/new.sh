# Creates <name> from rz-pros's template <template>, with its placeholders filled in: sh tests/new.sh <template> <name>
set -e
template=$1
name=$2
cp -R "$CONDA_PREFIX/share/rz-pros/templates/$template" "$name"
find "$name" -depth -name '*{{name}}*' -execdir sh -c 'mv "$1" "$(echo "$1" | sed s/{{name}}/'"$name"'/g)"' _ {} \;
find "$name" -type f -exec sed -i -e "s/[{][{]name[}][}]/$name/g" \
    -e "s/[{][{]package[}][}]/$(echo "$name" | tr A-Z a-z)/g" {} +
